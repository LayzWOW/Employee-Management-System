/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Attendance.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Attendance.h"

#include <stdexcept>
#include <utility>

#include "core/Shift.h"
#include "core/Util.h"

AttendanceRecord::AttendanceRecord(std::string employeeId, std::string date, std::string clockIn,
        std::string clockOut, bool late, double overtimeHours)
    : employeeId_(std::move(employeeId)),
    date_(std::move(date)),
    clockIn_(std::move(clockIn)),
    clockOut_(std::move(clockOut)),
    late_(late),
    overtimeHours_(overtimeHours) {}

    void AttendanceRecord::close(const std::string& clockOut, double overtimeHours) {
        clockOut_ = clockOut;
        overtimeHours_ = overtimeHours;
    }

std::string AttendanceRecord::toCSV() const {
    return employeeId_ + "," + date_ + "," + clockIn_ + "," + clockOut_ + "," + (late_ ? "1" : "0") +
        "," + Util::money(overtimeHours_);
}

std::string AttendanceRecord::describe() const {
    return date_ + "  in " + clockIn_ + "  out " + (clockOut_.empty() ? "--:--" : clockOut_) +
        (late_ ? "  LATE" : "") + "  OT " + Util::money(overtimeHours_) + "h";
}

AttendanceManager::AttendanceManager(const EmployeeManager& employees, const Roster& roster,
        std::string filePath)
    : employees_(employees), roster_(roster), filePath_(std::move(filePath)) {}

    void AttendanceManager::load() {
        records_.clear();
        for (const auto& line : Util::readLines(filePath_)) {
            auto f = Util::split(line, ',');
            if (f.size() < 6) continue;
            double ot = 0;
            Util::parseDouble(f[5], ot);
            records_.emplace_back(f[0], f[1], f[2], f[3], f[4] == "1", ot);
        }
    }

void AttendanceManager::save() const {
    std::vector<std::string> lines;
    for (const auto& r : records_) lines.push_back(r.toCSV());
    Util::writeLines(filePath_, lines);
}

AttendanceRecord* AttendanceManager::findRecord(const std::string& employeeId, const std::string& date) {
    for (auto& r : records_)
        if (r.getEmployeeId() == employeeId && r.getDate() == date) return &r;
    return nullptr;
}

AttendanceRecord& AttendanceManager::clockIn(const std::string& employeeId, const std::string& date,
        const std::string& time) {
    const Employee* e = employees_.findEmployee(employeeId);
    if (!e) throw std::invalid_argument("Employee " + employeeId + " not found");
    if (!e->isActive()) throw std::invalid_argument("Employee " + employeeId + " is not active");
    if (!Util::isValidDate(date)) throw std::invalid_argument("Invalid date");
    if (!Util::isValidTime(time)) throw std::invalid_argument("Invalid time (use HH:MM)");
    if (roster_.isUnavailable(employeeId, date))
        throw std::invalid_argument(employeeId + " is on approved leave on " + date);
    if (findRecord(employeeId, date)) throw std::invalid_argument("Already clocked in on " + date);

    ShiftType type = roster_.getShift(employeeId, date).value_or(e->getDefaultShift());
    auto shift = Shift::create(type);
    bool late = Util::timeToMinutes(time) > Util::timeToMinutes(shift->getStartTime()) + LATE_GRACE_MINUTES;
    records_.emplace_back(employeeId, date, time, "", late, 0.0);
    save();
    return records_.back();
}

AttendanceRecord& AttendanceManager::clockOut(const std::string& employeeId, const std::string& date,
        const std::string& time) {
    if (!Util::isValidTime(time)) throw std::invalid_argument("Invalid time (use HH:MM)");
    AttendanceRecord* r = findRecord(employeeId, date);
    if (!r) throw std::invalid_argument("No clock in found for " + employeeId + " on " + date);
    if (!r->isOpen()) throw std::invalid_argument("Already clocked out on " + date);
    int worked = Util::timeToMinutes(time) - Util::timeToMinutes(r->getClockIn());
    if (worked <= 0) throw std::invalid_argument("Clock out must be after clock in");

    const Employee* e = employees_.findEmployee(employeeId);
    ShiftType type = roster_.getShift(employeeId, date).value_or(e->getDefaultShift());
    int standardMinutes = Shift::create(type)->getStandardHours() * 60;
    double overtime = worked > standardMinutes ? (worked - standardMinutes) / 60.0 : 0.0;
    r->close(time, overtime);
    save();
    return *r;
}

std::vector<const AttendanceRecord*> AttendanceManager::getRecordsFor(const std::string& employeeId) const {
    std::vector<const AttendanceRecord*> out;
    for (const auto& r : records_)
        if (r.getEmployeeId() == employeeId) out.push_back(&r);
    return out;
}

double AttendanceManager::getTotalOvertime(const std::string& employeeId) const {
    double total = 0;
    for (const auto& r : records_)
        if (r.getEmployeeId() == employeeId) total += r.getOvertimeHours();
    return total;
}


// ---------------- UML Alignment Additions ----------------
AttendanceRecord::AttendanceRecord(std::string recID, std::string clockIn)
    : employeeId_(std::move(recID)),
      clockIn_(std::move(clockIn)),
      late_(false),
      overtimeHours_(0.0) {}

void AttendanceRecord::recordClockIn(const std::string &time) { clockIn_ = time; }

void AttendanceRecord::recordClockOut(const std::string &time) { clockOut_ = time; }

std::string AttendanceRecord::punctuality(const std::string &standardStart) const {
  return (clockIn_ > standardStart) ? "Late" : "On Time";
}

double AttendanceRecord::calculateOvertime(double standardHours) const {
  return overtimeHours_ > 0.0 ? overtimeHours_ : (standardHours > 8.0 ? standardHours - 8.0 : 0.0);
}
