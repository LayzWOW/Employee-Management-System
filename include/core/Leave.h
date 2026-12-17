/*****************************************************************
 * Classes  : LeaveRequest, LeaveManager
 * Module   : Leave and Attendance
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : LeaveManager is associated with EmployeeManager and,
 *            on approval, updates the Roster (FR-LVE-004).
 *            Annual leave balance is tracked (FR-LVE-003).
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

#include "core/EmployeeManager.h"
#include "core/Roster.h"
#include "core/Types.h"

class LeaveRequest {
 public:
  LeaveRequest(std::string id, std::string type, std::string start, std::string end);
  LeaveRequest(std::string id, std::string employeeId, LeaveType type, std::string startDate,
               std::string endDate, LeaveStatus status = LeaveStatus::Pending);

  const std::string& getId() const { return id_; }
  const std::string& getEmployeeId() const { return employeeId_; }
  LeaveType getType() const { return type_; }
  const std::string& getStartDate() const { return startDate_; }
  const std::string& getEndDate() const { return endDate_; }
  LeaveStatus getStatus() const { return status_; }
  void setStatus(LeaveStatus s) { status_ = s; }
  int getDays() const;  // inclusive
  bool submitRequest();
  void updateApprovalStatus(const std::string& status);
  int deductLeaveBalance(int currentBal) const;
  int calculateLeaveDays() const { return getDays(); }
  bool overlaps(const std::string& start, const std::string& end) const;
  std::string toCSV() const;
  std::string describe() const;

 private:
  std::string id_;
  std::string employeeId_;
  LeaveType type_;
  std::string startDate_;
  std::string endDate_;
  LeaveStatus status_;
};

class LeaveManager {
 public:
  static constexpr int ANNUAL_ALLOWANCE_DAYS = 14;

  LeaveManager(const EmployeeManager& employees, std::string filePath);

  void load();
  void save() const;

  LeaveRequest& submitRequest(const std::string& employeeId, LeaveType type,
                              const std::string& startDate, const std::string& endDate);
  void approveRequest(const std::string& requestId, Roster& roster);
  void rejectRequest(const std::string& requestId);
  int cancelPendingForEmployee(const std::string& employeeId);

  int getAnnualBalance(const std::string& employeeId) const;
  const LeaveRequest* findRequest(const std::string& requestId) const;
  std::vector<const LeaveRequest*> getAllRequests() const;
  std::vector<const LeaveRequest*> getRequestsFor(const std::string& employeeId) const;

 private:
  LeaveRequest& requireRequest(const std::string& requestId);
  std::string generateId() const;

  const EmployeeManager& employees_;
  std::string filePath_;
  std::vector<LeaveRequest> requests_;
};
