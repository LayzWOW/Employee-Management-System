/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Leave.cpp
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Leave.h"

#include <algorithm>
#include <cstdio>
#include <stdexcept>
#include <utility>

#include "core/Util.h"

LeaveRequest::LeaveRequest(std::string id, std::string employeeId,
                           LeaveType type, std::string startDate,
                           std::string endDate, LeaveStatus status)
    : id_(std::move(id)), employeeId_(std::move(employeeId)), type_(type),
      startDate_(std::move(startDate)), endDate_(std::move(endDate)),
      status_(status) {}

int LeaveRequest::getDays() const {
    return static_cast<int>(Util::dateToDays(endDate_) -
                            Util::dateToDays(startDate_)) +
           1;
}

bool LeaveRequest::overlaps(const std::string &start,
                            const std::string &end) const {
    return Util::dateToDays(start) <= Util::dateToDays(endDate_) &&
           Util::dateToDays(end) >= Util::dateToDays(startDate_);
}

std::string LeaveRequest::toCSV() const {
    return id_ + "," + employeeId_ + "," + Types::toString(type_) + "," +
           startDate_ + "," + endDate_ + "," + Types::toString(status_);
}

std::string LeaveRequest::describe() const {
    return id_ + "  " + employeeId_ + "  " + Types::toString(type_) + "  " +
           startDate_ + " to " + endDate_ + " (" + std::to_string(getDays()) +
           "d)  " + Types::toString(status_);
}

LeaveManager::LeaveManager(const EmployeeManager &employees,
                           std::string filePath)
    : employees_(employees), filePath_(std::move(filePath)) {}

void LeaveManager::load() {
    requests_.clear();
    for (const auto &line : Util::readLines(filePath_)) {
        auto f = Util::split(line, ',');
        if (f.size() < 6)
            continue;
        requests_.emplace_back(f[0], f[1], Types::parseLeaveType(f[2]), f[3],
                               f[4], Types::parseLeaveStatus(f[5]));
    }
}

void LeaveManager::save() const {
    std::vector<std::string> lines;
    for (const auto &r : requests_)
        lines.push_back(r.toCSV());
    Util::writeLines(filePath_, lines);
}

std::string LeaveManager::generateId() const {
    int maxNum = 0;
    for (const auto &r : requests_) {
        try {
            maxNum = std::max(maxNum, std::stoi(r.getId().substr(3)));
        } catch (...) {
        }
    }
    char buf[16];
    std::snprintf(buf, sizeof(buf), "LV-%03d", maxNum + 1);
    return buf;
}

int LeaveManager::getAnnualBalance(const std::string &employeeId) const {
    int used = 0;
    for (const auto &r : requests_)
        if (r.getEmployeeId() == employeeId &&
            r.getType() == LeaveType::Annual &&
            r.getStatus() == LeaveStatus::Approved)
            used += r.getDays();
    return ANNUAL_ALLOWANCE_DAYS - used;
}

LeaveRequest &LeaveManager::submitRequest(const std::string &employeeId,
                                          LeaveType type,
                                          const std::string &startDate,
                                          const std::string &endDate) {
    const Employee *e = employees_.findEmployee(employeeId);
    if (!e)
        throw std::invalid_argument("Employee " + employeeId + " not found");
    if (!e->isActive())
        throw std::invalid_argument("Employee " + employeeId +
                                    " is not active");
    if (!Util::isValidDate(startDate) || !Util::isValidDate(endDate))
        throw std::invalid_argument("Invalid date (use YYYY-MM-DD)");
    if (Util::dateToDays(endDate) < Util::dateToDays(startDate))
        throw std::invalid_argument("End date is before start date");
    for (const auto &r : requests_)
        if (r.getEmployeeId() == employeeId &&
            r.getStatus() != LeaveStatus::Rejected &&
            r.overlaps(startDate, endDate))
            throw std::invalid_argument("Overlaps existing request " +
                                        r.getId());
    LeaveRequest req(generateId(), employeeId, type, startDate, endDate);
    if (type == LeaveType::Annual &&
        req.getDays() > getAnnualBalance(employeeId))
        throw std::invalid_argument(
            "Not enough annual leave (balance " +
            std::to_string(getAnnualBalance(employeeId)) + " days)");
    requests_.push_back(req);
    save();
    return requests_.back();
}

LeaveRequest &LeaveManager::requireRequest(const std::string &requestId) {
    for (auto &r : requests_)
        if (r.getId() == requestId)
            return r;
    throw std::invalid_argument("Leave request " + requestId + " not found");
}

void LeaveManager::approveRequest(const std::string &requestId,
                                  Roster &roster) {
    LeaveRequest &r = requireRequest(requestId);
    if (r.getStatus() != LeaveStatus::Pending)
        throw std::invalid_argument(requestId + " is already " +
                                    Types::toString(r.getStatus()));
    if (r.getType() == LeaveType::Annual &&
        r.getDays() > getAnnualBalance(r.getEmployeeId()))
        throw std::invalid_argument("Not enough annual leave balance");
    r.setStatus(LeaveStatus::Approved);
    long a = Util::dateToDays(r.getStartDate()),
         b = Util::dateToDays(r.getEndDate());
    for (long d = a; d <= b; ++d)
        roster.markUnavailable(r.getEmployeeId(), Util::daysToDate(d));
    save();
}

void LeaveManager::rejectRequest(const std::string &requestId) {
    LeaveRequest &r = requireRequest(requestId);
    if (r.getStatus() != LeaveStatus::Pending)
        throw std::invalid_argument(requestId + " is already " +
                                    Types::toString(r.getStatus()));
    r.setStatus(LeaveStatus::Rejected);
    save();
}

const LeaveRequest *
LeaveManager::findRequest(const std::string &requestId) const {
    for (const auto &r : requests_)
        if (r.getId() == requestId)
            return &r;
    return nullptr;
}

std::vector<const LeaveRequest *> LeaveManager::getAllRequests() const {
    std::vector<const LeaveRequest *> out;
    for (const auto &r : requests_)
        out.push_back(&r);
    return out;
}

std::vector<const LeaveRequest *>
LeaveManager::getRequestsFor(const std::string &employeeId) const {
    std::vector<const LeaveRequest *> out;
    for (const auto &r : requests_)
        if (r.getEmployeeId() == employeeId)
            out.push_back(&r);
    return out;
}

int LeaveManager::cancelPendingForEmployee(const std::string &employeeId) {
    int cancelled = 0;
    for (auto &r : requests_) {
        if (r.getEmployeeId() == employeeId &&
            r.getStatus() == LeaveStatus::Pending) {
            r.setStatus(LeaveStatus::Rejected);
            ++cancelled;
        }
    }
    if (cancelled > 0)
        save();
    return cancelled;
}

// ---------------- UML Alignment Additions ----------------
LeaveRequest::LeaveRequest(std::string id, std::string type, std::string start,
                           std::string end)
    : id_(std::move(id)), type_(Types::parseLeaveType(type)),
      startDate_(std::move(start)), endDate_(std::move(end)),
      status_(LeaveStatus::Pending) {}

bool LeaveRequest::submitRequest() {
    status_ = LeaveStatus::Pending;
    return !id_.empty() && !startDate_.empty() && !endDate_.empty();
}

void LeaveRequest::updateApprovalStatus(const std::string &status) {
    status_ = Types::parseLeaveStatus(status);
}

int LeaveRequest::deductLeaveBalance(int currentBal) const {
    return currentBal - getDays();
}
