/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Department.cpp
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Department.h"

#include <algorithm>
#include <stdexcept>

Department::Department(std::string id, std::string name, std::string location,
                       double budget)
    : deptID_(std::move(id)), deptName_(std::move(name)),
      location_(std::move(location)), budget_(budget) {
    if (deptID_.empty())
        throw std::invalid_argument("Department ID cannot be empty.");
    if (deptName_.empty())
        throw std::invalid_argument("Department name cannot be empty.");
}

void Department::addMember(const Employee *emp) {
    if (!emp)
        throw std::invalid_argument("Cannot add null employee to department.");
    auto it =
        std::find_if(members_.begin(), members_.end(), [&](const Employee *m) {
            return m->getId() == emp->getId();
        });
    if (it == members_.end()) {
        members_.push_back(emp);
    }
}

void Department::removeMember(const std::string &empID) {
    members_.erase(
        std::remove_if(members_.begin(), members_.end(),
                       [&](const Employee *m) { return m->getId() == empID; }),
        members_.end());
}

int Department::getDepartmentHeadcount() const {
    return static_cast<int>(members_.size());
}

double Department::getDepartmentPayroll() const {
    double total = 0.0;
    for (const Employee *emp : members_) {
        if (emp && emp->isActive()) {
            total += emp->calculatePay();
        }
    }
    return total;
}
