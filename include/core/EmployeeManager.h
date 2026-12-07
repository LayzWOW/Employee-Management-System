/*****************************************************************
 * Class    : EmployeeManager
 * Module   : Employee Management
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : Owns all Employee objects (composition) and keeps them
 *            in a CSV file.  addEmployee() and findEmployee() are
 *            overloaded.  Delete is a SOFT delete (terminate), as
 *            required by FR-EMP-008.
 *****************************************************************/
#pragma once
#include <memory>
#include <string>
#include <vector>

#include "core/Employee.h"

class EmployeeManager {
 public:
  explicit EmployeeManager(std::string filePath);

  void load();
  void save() const;
  void seedDefaults();  // demo data used on the very first run

  // OVERLOAD 3: add a ready made object
  Employee& addEmployee(std::unique_ptr<Employee> employee);
  // OVERLOAD 4: add from raw values (id is generated)
  Employee& addEmployee(const std::string& first, const std::string& last, double salary,
                        EmployeeRole role, ShiftType shift, const std::string& detail = "");

  // OVERLOAD 5: find by id
  Employee* findEmployee(const std::string& id);
  const Employee* findEmployee(const std::string& id) const;
  // OVERLOAD 6: find by full name
  Employee* findEmployee(const std::string& first, const std::string& last);

  // Pass empty strings / negative salary to keep the old value
  void modifyEmployee(const std::string& id, const std::string& first, const std::string& last,
                      double salary, const std::string& detail);
  void changeDefaultShift(const std::string& id, ShiftType shift);
  void terminateEmployee(const std::string& id);  // soft delete

  std::vector<const Employee*> getAllEmployees() const;
  std::vector<const Employee*> getActiveEmployees() const;
  size_t count() const { return employees_.size(); }
  int getNextSequence() const { return nextSequence_; }
  bool isAutoSave() const { return autoSave_; }
  void setAutoSave(bool autoSave) { autoSave_ = autoSave; }

 private:
  std::string generateId() const;
  Employee& requireEmployee(const std::string& id);

  std::string filePath_;
  std::vector<std::unique_ptr<Employee>> employees_;
  int nextSequence_ = 1;
  bool autoSave_ = true;
};
