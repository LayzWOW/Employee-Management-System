/*****************************************************************
 * File     : Types.h
 * Purpose  : Shared enums and enum <-> string helpers
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#pragma once
#include <string>

enum class EmployeeRole { Cook, Manager, Attendant, Mechanic };
enum class ShiftType { Morning, Afternoon };
enum class EmployeeStatus { Active, OnLeave, Suspended, Terminated };
enum class UserRole { Admin, Manager, Staff };
enum class LeaveType { Annual, Sick, Unpaid };
enum class LeaveStatus { Pending, Approved, Rejected };

namespace Types {
std::string toString(EmployeeRole r);
std::string toString(ShiftType s);
std::string toString(EmployeeStatus s);
std::string toString(UserRole r);
std::string toString(LeaveType t);
std::string toString(LeaveStatus s);

EmployeeRole parseEmployeeRole(const std::string& s);
ShiftType parseShift(const std::string& s);
EmployeeStatus parseStatus(const std::string& s);
UserRole parseUserRole(const std::string& s);
LeaveType parseLeaveType(const std::string& s);
LeaveStatus parseLeaveStatus(const std::string& s);
}  // namespace Types
