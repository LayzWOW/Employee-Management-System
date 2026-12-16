/*****************************************************************
 * Class    : Roster
 * Module   : Shift Scheduling
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : Association with EmployeeManager (read only).
 *            Aggregates ShiftAssignment records.
 *            assignShift() is overloaded (single day / date range).
 *            Rules: one shift per employee per day (FR-SFT-002),
 *            no scheduling on approved leave (FR-LVE-004),
 *            warning when a shift has no Cook (FR-SFT-006).
 *****************************************************************/
#pragma once
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "core/EmployeeManager.h"
#include "core/Types.h"

struct ShiftAssignment {
  std::string employeeId;
  std::string date;
  ShiftType shift;
};

class Roster {
 public:
  Roster(const EmployeeManager& employees, std::string filePath);

  void load();
  void save() const;

  // OVERLOAD 7: one day
  void assignShift(const std::string& employeeId, const std::string& date, ShiftType shift);
  // OVERLOAD 8: inclusive date range (all or nothing)
  void assignShift(const std::string& employeeId, const std::string& startDate,
                   const std::string& endDate, ShiftType shift);

  void swapShift(const std::string& employeeId, const std::string& date, ShiftType newShift);
  void removeAssignment(const std::string& employeeId, const std::string& date);
  int removeFutureAssignmentsForEmployee(const std::string& employeeId, const std::string& fromDate);

  void markUnavailable(const std::string& employeeId, const std::string& date);
  bool isUnavailable(const std::string& employeeId, const std::string& date) const;

  std::optional<ShiftType> getShift(const std::string& employeeId, const std::string& date) const;
  std::vector<std::string> getEmployeesOnShift(const std::string& date, ShiftType shift) const;
  std::vector<std::string> coverageWarnings(const std::string& date) const;
  std::vector<std::string> describeDay(const std::string& date) const;
  size_t assignmentCount() const { return assignments_.size(); }

 private:
  void validate(const std::string& employeeId, const std::string& date) const;
  void requireDate(const std::string& date) const;

  const EmployeeManager& employees_;
  std::string filePath_;
  std::vector<ShiftAssignment> assignments_;
  std::set<std::pair<std::string, std::string>> unavailable_;
};
