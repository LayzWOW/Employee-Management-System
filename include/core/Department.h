/*****************************************************************
 * Class    : Department
 * Module   : Employee Management
 *
 * OO notes : Aggregates Employee pointers (non-owning) to group
 *            employees by department and compute headcount/payroll.
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

#include "core/Employee.h"

class Department {
 public:
  Department(std::string id, std::string name, std::string location, double budget = 0.0);

  const std::string& getDeptID() const { return deptID_; }
  const std::string& getDeptName() const { return deptName_; }
  const std::string& getLocation() const { return location_; }
  double getBudget() const { return budget_; }
  void setBudget(double budget) { budget_ = budget; }

  void addMember(const Employee* emp);
  void removeMember(const std::string& empID);
  int getDepartmentHeadcount() const;
  double getDepartmentPayroll() const;

 private:
  std::string deptID_;
  std::string deptName_;
  std::string location_;
  double budget_;
  std::vector<const Employee*> members_;
};
