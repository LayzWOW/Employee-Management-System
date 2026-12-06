#include "core/Shift.h"

std::string Shift::describe() const {
  return getName() + " (" + getStartTime() + " to " + getEndTime() + ")";
}

std::unique_ptr<Shift> Shift::create(ShiftType type) {
  if (type == ShiftType::Morning) return std::make_unique<MorningShift>();
  return std::make_unique<AfternoonShift>();
}
