/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Roster.cpp
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Roster.h"

#include <stdexcept>
#include <utility>

#include "core/Util.h"

Roster::Roster(const EmployeeManager &employees, std::string filePath)
    : employees_(employees), filePath_(std::move(filePath)) {}

void Roster::load() {
    assignments_.clear();
    unavailable_.clear();
    for (const auto &line : Util::readLines(filePath_)) {
        auto f = Util::split(line, ',');
        if (f[0] == "A" && f.size() >= 4)
            assignments_.push_back({f[1], f[2], Types::parseShift(f[3])});
        else if (f[0] == "U" && f.size() >= 3)
            unavailable_.insert({f[1], f[2]});
    }
}

void Roster::save() const {
    std::vector<std::string> lines;
    for (const auto &a : assignments_)
        lines.push_back("A," + a.employeeId + "," + a.date + "," +
                        Types::toString(a.shift));
    for (const auto &u : unavailable_)
        lines.push_back("U," + u.first + "," + u.second);
    Util::writeLines(filePath_, lines);
}

void Roster::requireDate(const std::string &date) const {
    if (!Util::isValidDate(date))
        throw std::invalid_argument("Invalid date (use YYYY-MM-DD): " + date);
}

void Roster::validate(const std::string &employeeId,
                      const std::string &date) const {
    requireDate(date);
    const Employee *e = employees_.findEmployee(employeeId);
    if (!e)
        throw std::invalid_argument("Employee " + employeeId + " not found");
    if (!e->isActive())
        throw std::invalid_argument("Employee " + employeeId +
                                    " is not active");
    if (isUnavailable(employeeId, date))
        throw std::invalid_argument(employeeId + " is on approved leave on " +
                                    date);
    if (getShift(employeeId, date))
        throw std::invalid_argument(employeeId + " already has a shift on " +
                                    date + " (use Swap to change it)");
}

void Roster::assignShift(const std::string &employeeId, const std::string &date,
                         ShiftType shift) {
    validate(employeeId, date);
    assignments_.push_back({employeeId, date, shift});
    save();
}

void Roster::assignShift(const std::string &employeeId,
                         const std::string &startDate,
                         const std::string &endDate, ShiftType shift) {
    requireDate(startDate);
    requireDate(endDate);
    long a = Util::dateToDays(startDate), b = Util::dateToDays(endDate);
    if (b < a)
        throw std::invalid_argument("End date is before start date");
    if (b - a > 62)
        throw std::invalid_argument("Range too long (max 63 days)");
    for (long d = a; d <= b; ++d)
        validate(employeeId, Util::daysToDate(d)); // check everything first
    for (long d = a; d <= b; ++d)
        assignments_.push_back({employeeId, Util::daysToDate(d), shift});
    save();
}

void Roster::swapShift(const std::string &employeeId, const std::string &date,
                       ShiftType newShift) {
    requireDate(date);
    for (auto &a : assignments_) {
        if (a.employeeId == employeeId && a.date == date) {
            if (a.shift == newShift)
                throw std::invalid_argument("Already on that shift");
            a.shift = newShift;
            save();
            return;
        }
    }
    throw std::invalid_argument(employeeId + " has no shift on " + date +
                                " to swap");
}

void Roster::removeAssignment(const std::string &employeeId,
                              const std::string &date) {
    for (auto it = assignments_.begin(); it != assignments_.end(); ++it) {
        if (it->employeeId == employeeId && it->date == date) {
            assignments_.erase(it);
            save();
            return;
        }
    }
    throw std::invalid_argument(employeeId + " has no shift on " + date);
}

void Roster::markUnavailable(const std::string &employeeId,
                             const std::string &date) {
    unavailable_.insert({employeeId, date});
    for (auto it = assignments_.begin(); it != assignments_.end();) {
        if (it->employeeId == employeeId && it->date == date)
            it = assignments_.erase(it);
        else
            ++it;
    }
    save();
}

bool Roster::isUnavailable(const std::string &employeeId,
                           const std::string &date) const {
    return unavailable_.count({employeeId, date}) > 0;
}

std::optional<ShiftType> Roster::getShift(const std::string &employeeId,
                                          const std::string &date) const {
    for (const auto &a : assignments_)
        if (a.employeeId == employeeId && a.date == date)
            return a.shift;
    return std::nullopt;
}

std::vector<std::string> Roster::getEmployeesOnShift(const std::string &date,
                                                     ShiftType shift) const {
    std::vector<std::string> out;
    for (const auto &a : assignments_)
        if (a.date == date && a.shift == shift)
            out.push_back(a.employeeId);
    return out;
}

std::vector<std::string>
Roster::coverageWarnings(const std::string &date) const {
    std::vector<std::string> warnings;
    for (ShiftType s : {ShiftType::Morning, ShiftType::Afternoon}) {
        bool hasCook = false;
        for (const auto &id : getEmployeesOnShift(date, s)) {
            const Employee *e = employees_.findEmployee(id);
            if (e && e->getRole() == EmployeeRole::Cook)
                hasCook = true;
        }
        if (!hasCook)
            warnings.push_back("WARNING: no Cook on the " + Types::toString(s) +
                               " shift on " + date);
    }
    return warnings;
}

std::vector<std::string> Roster::describeDay(const std::string &date) const {
    std::vector<std::string> lines;
    for (ShiftType s : {ShiftType::Morning, ShiftType::Afternoon}) {
        lines.push_back(Types::toString(s) + " shift on " + date + ":");
        auto ids = getEmployeesOnShift(date, s);
        if (ids.empty())
            lines.push_back("  (nobody scheduled)");
        for (const auto &id : ids) {
            const Employee *e = employees_.findEmployee(id);
            lines.push_back(
                "  " + id + "  " +
                (e ? e->getFullName() + " (" + e->getRoleName() + ")" : "?"));
        }
    }
    return lines;
}

int Roster::removeFutureAssignmentsForEmployee(const std::string &employeeId,
                                               const std::string &fromDate) {
    int removed = 0;
    for (auto it = assignments_.begin(); it != assignments_.end();) {
        if (it->employeeId == employeeId && it->date >= fromDate) {
            it = assignments_.erase(it);
            ++removed;
        } else {
            ++it;
        }
    }
    if (removed > 0)
        save();
    return removed;
}
