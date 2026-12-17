/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : EmployeeManager.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/EmployeeManager.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

#include "core/Util.h"

EmployeeManager::EmployeeManager(std::string filePath) : filePath_(std::move(filePath)) {}

void EmployeeManager::load() {
  employees_.clear();
  for (const auto& line : Util::readLines(filePath_)) {
    if (line[0] == '#') continue;
    employees_.push_back(Employee::fromCSV(line));
  }
}

void EmployeeManager::save() const {
  std::vector<std::string> lines;
  lines.push_back("#id,role,first,last,salary,shift,status,detail");
  for (const auto& e : employees_) lines.push_back(e->toCSV());
  Util::writeLines(filePath_, lines);
}

void EmployeeManager::seedDefaults() {
  addEmployee("Ali", "Hassan", 2500, EmployeeRole::Cook, ShiftType::Morning, "2027-06-30");
  addEmployee("Siti", "Aminah", 2600, EmployeeRole::Cook, ShiftType::Afternoon, "2027-03-15");
  addEmployee("Raj", "Kumar", 4500, EmployeeRole::Manager, ShiftType::Morning, "Food Service Team");
  addEmployee("Mei", "Ling", 1800, EmployeeRole::Attendant, ShiftType::Afternoon, "Counter A");
  addEmployee("Ahmad", "Faiz", 2800, EmployeeRole::Mechanic, ShiftType::Morning, "Wrench Set A");
  addEmployee("Nur", "Aisyah", 1750, EmployeeRole::Attendant, ShiftType::Morning, "Counter B");
}

std::string EmployeeManager::generateId() const {
  int maxNum = 10000;
  for (const auto& e : employees_) {
    const std::string& id = e->getId();
    if (id.rfind("EMP-", 0) == 0) {
      try {
        maxNum = std::max(maxNum, std::stoi(id.substr(4)));
      } catch (...) {
      }
    }
  }
  return "EMP-" + std::to_string(maxNum + 1);
}

Employee& EmployeeManager::addEmployee(std::unique_ptr<Employee> employee) {
  if (!employee) throw std::invalid_argument("Employee is null");
  if (findEmployee(employee->getId())) throw std::invalid_argument("Duplicate ID " + employee->getId());
  employees_.push_back(std::move(employee));
  save();
  return *employees_.back();
}

Employee& EmployeeManager::addEmployee(const std::string& first, const std::string& last,
                                       double salary, EmployeeRole role, ShiftType shift,
                                       const std::string& detail) {
  if (Util::trim(first).empty() || Util::trim(last).empty())
    throw std::invalid_argument("First name and last name are required");
  if (salary < 0) throw std::invalid_argument("Salary cannot be negative");
  return addEmployee(Employee::create(role, generateId(), first, last, salary, shift, detail));
}

Employee* EmployeeManager::findEmployee(const std::string& id) {
  for (auto& e : employees_)
    if (e->getId() == id) return e.get();
  return nullptr;
}

const Employee* EmployeeManager::findEmployee(const std::string& id) const {
  for (const auto& e : employees_)
    if (e->getId() == id) return e.get();
  return nullptr;
}

Employee* EmployeeManager::findEmployee(const std::string& first, const std::string& last) {
  for (auto& e : employees_)
    if (e->getFirstName() == first && e->getLastName() == last) return e.get();
  return nullptr;
}

Employee& EmployeeManager::requireEmployee(const std::string& id) {
  Employee* e = findEmployee(id);
  if (!e) throw std::invalid_argument("Employee " + id + " not found");
  return *e;
}

void EmployeeManager::modifyEmployee(const std::string& id, const std::string& first,
                                     const std::string& last, double salary,
                                     const std::string& detail) {
  Employee& e = requireEmployee(id);
  if (e.getStatus() == EmployeeStatus::Terminated)
    throw std::invalid_argument("Employee " + id + " is terminated and cannot be modified");
  if (!Util::trim(first).empty()) e.setFirstName(first);
  if (!Util::trim(last).empty()) e.setLastName(last);
  if (salary >= 0) e.setSalary(salary);
  if (!Util::trim(detail).empty()) e.setDetail(detail);
  save();
}

void EmployeeManager::changeDefaultShift(const std::string& id, ShiftType shift) {
  Employee& e = requireEmployee(id);
  if (e.getStatus() == EmployeeStatus::Terminated)
    throw std::invalid_argument("Employee " + id + " is terminated");
  e.setDefaultShift(shift);
  save();
}

void EmployeeManager::terminateEmployee(const std::string& id) {
  Employee& e = requireEmployee(id);
  if (e.getStatus() == EmployeeStatus::Terminated)
    throw std::invalid_argument("Employee " + id + " is already terminated");
  e.setStatus(EmployeeStatus::Terminated);  // record stays for accounting history
  save();
}

std::vector<const Employee*> EmployeeManager::getAllEmployees() const {
  std::vector<const Employee*> out;
  for (const auto& e : employees_) out.push_back(e.get());
  return out;
}

std::vector<const Employee*> EmployeeManager::getActiveEmployees() const {
  std::vector<const Employee*> out;
  for (const auto& e : employees_)
    if (e->isActive()) out.push_back(e.get());
  return out;
}
