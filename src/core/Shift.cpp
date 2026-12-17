/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Shift.cpp
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Shift.h"
#include "core/Employee.h"

std::string Shift::describe() const {
    return getName() + " (" + getStartTime() + " to " + getEndTime() + ")";
}

std::unique_ptr<Shift> Shift::create(ShiftType type) {
    if (type == ShiftType::Morning)
        return std::make_unique<MorningShift>();
    return std::make_unique<AfternoonShift>();
}

ShiftSchedule::ShiftSchedule(std::string schedID, std::string date,
                             std::string type)
    : scheduleID_(std::move(schedID)), shiftDate_(std::move(date)),
      shiftType_(std::move(type)), isAvailable_(true) {}

bool ShiftSchedule::assignShift(Employee *emp, const std::string &date,
                                const std::string &type) {
    if (!emp || !isAvailable_)
        return false;
    shiftDate_ = date;
    shiftType_ = type;
    emp->setDefaultShift(Types::parseShift(type));
    return true;
}

void ShiftSchedule::swapShift(Employee *emp, const std::string &date,
                              const std::string &type) {
    if (!emp)
        return;
    shiftDate_ = date;
    shiftType_ = type;
    emp->setDefaultShift(Types::parseShift(type));
}

bool ShiftSchedule::checkRoleCoverage(const std::vector<Employee *> &employees,
                                      const std::string &shiftType) const {
    ShiftType target = Types::parseShift(shiftType);
    for (const auto *emp : employees) {
        if (emp && emp->isActive() && emp->getDefaultShift() == target) {
            return true;
        }
    }
    return false;
}

void ShiftSchedule::markUnavailable(const std::string &date) {
    if (shiftDate_ == date || date.empty()) {
        isAvailable_ = false;
    }
}
