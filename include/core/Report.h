/*****************************************************************
 * Classes  : Report (abstract), AccountingReport, StaffingReport
 * Module   : Reporting
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : Report is the abstract superclass.  Subclasses override
 *            title(), generate() and toCSVRows() (polymorphism).
 *            Both reports only read active employees.
 *****************************************************************/
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/EmployeeManager.h"

class Report {
 public:
  explicit Report(const EmployeeManager& employees) : employees_(employees) {}
  virtual ~Report() = default;

  virtual std::string title() const = 0;
  virtual std::vector<std::string> generate() const = 0;   // text lines for the screen
  virtual std::vector<std::string> toCSVRows() const = 0;  // rows for CSV export
  void exportCSV(const std::string& path) const;           // FR-REP-011

 protected:
  const EmployeeManager& employees_;
};

class AccountingReport : public Report {
 public:
  using Report::Report;
  std::string title() const override { return "Employee Accounting Report"; }
  std::vector<std::string> generate() const override;
  std::vector<std::string> toCSVRows() const override;
  double getTotalPayroll() const;
  double getPayrollByRole(EmployeeRole role) const;
  double getPayrollByShift(ShiftType shift) const;
};

class StaffingReport : public Report {
 public:
  using Report::Report;
  std::string title() const override { return "Staffing Report"; }
  std::vector<std::string> generate() const override;
  std::vector<std::string> toCSVRows() const override;
  int getHeadcount() const;
  int getHeadcountByRole(EmployeeRole role) const;
  int getHeadcountByShift(ShiftType shift) const;
  int getMatrixCount(EmployeeRole role, ShiftType shift) const;
};
