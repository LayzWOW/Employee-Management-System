/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Types.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Types.h"

#include <stdexcept>

namespace Types {

std::string toString(EmployeeRole r) {
  switch (r) {
    case EmployeeRole::Cook: return "Cook";
    case EmployeeRole::Manager: return "Manager";
    case EmployeeRole::Attendant: return "Attendant";
    case EmployeeRole::Mechanic: return "Mechanic";
  }
  return "Unknown";
}
std::string toString(ShiftType s) { return s == ShiftType::Morning ? "Morning" : "Afternoon"; }
std::string toString(EmployeeStatus s) {
  switch (s) {
    case EmployeeStatus::Active: return "Active";
    case EmployeeStatus::OnLeave: return "OnLeave";
    case EmployeeStatus::Suspended: return "Suspended";
    case EmployeeStatus::Terminated: return "Terminated";
  }
  return "Unknown";
}
std::string toString(UserRole r) {
  switch (r) {
    case UserRole::Admin: return "Admin";
    case UserRole::Manager: return "Manager";
    case UserRole::Staff: return "Staff";
  }
  return "Unknown";
}
std::string toString(LeaveType t) {
  switch (t) {
    case LeaveType::Annual: return "Annual";
    case LeaveType::Sick: return "Sick";
    case LeaveType::Unpaid: return "Unpaid";
  }
  return "Unknown";
}
std::string toString(LeaveStatus s) {
  switch (s) {
    case LeaveStatus::Pending: return "Pending";
    case LeaveStatus::Approved: return "Approved";
    case LeaveStatus::Rejected: return "Rejected";
  }
  return "Unknown";
}

EmployeeRole parseEmployeeRole(const std::string& s) {
  if (s == "Cook") return EmployeeRole::Cook;
  if (s == "Manager") return EmployeeRole::Manager;
  if (s == "Attendant") return EmployeeRole::Attendant;
  if (s == "Mechanic") return EmployeeRole::Mechanic;
  throw std::invalid_argument("Unknown employee role: " + s);
}
ShiftType parseShift(const std::string& s) {
  if (s == "Morning") return ShiftType::Morning;
  if (s == "Afternoon") return ShiftType::Afternoon;
  throw std::invalid_argument("Unknown shift: " + s);
}
EmployeeStatus parseStatus(const std::string& s) {
  if (s == "Active") return EmployeeStatus::Active;
  if (s == "OnLeave") return EmployeeStatus::OnLeave;
  if (s == "Suspended") return EmployeeStatus::Suspended;
  if (s == "Terminated") return EmployeeStatus::Terminated;
  throw std::invalid_argument("Unknown status: " + s);
}
UserRole parseUserRole(const std::string& s) {
  if (s == "Admin") return UserRole::Admin;
  if (s == "Manager") return UserRole::Manager;
  if (s == "Staff") return UserRole::Staff;
  throw std::invalid_argument("Unknown user role: " + s);
}
LeaveType parseLeaveType(const std::string& s) {
  if (s == "Annual") return LeaveType::Annual;
  if (s == "Sick") return LeaveType::Sick;
  if (s == "Unpaid") return LeaveType::Unpaid;
  throw std::invalid_argument("Unknown leave type: " + s);
}
LeaveStatus parseLeaveStatus(const std::string& s) {
  if (s == "Pending") return LeaveStatus::Pending;
  if (s == "Approved") return LeaveStatus::Approved;
  if (s == "Rejected") return LeaveStatus::Rejected;
  throw std::invalid_argument("Unknown leave status: " + s);
}

}  // namespace Types
