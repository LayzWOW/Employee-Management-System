/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Employee.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Employee.h"

#include <stdexcept>
#include <utility>

#include "core/Leave.h"
#include "core/Roster.h"
#include "core/Util.h"

Employee::Employee(std::string id, std::string firstName, std::string lastName, double salary,
        ShiftType defaultShift, std::string detail, EmployeeStatus status)
    : id_(std::move(id)),
    firstName_(Util::sanitize(firstName)),
    lastName_(Util::sanitize(lastName)),
    salary_(salary),
    defaultShift_(defaultShift),
    detail_(Util::sanitize(detail)),
    status_(status) {}

    void Employee::setFirstName(const std::string& v) {
        if (Util::trim(v).empty()) throw std::invalid_argument("First name cannot be empty");
        firstName_ = Util::sanitize(v);
    }

void Employee::setLastName(const std::string& v) {
    if (Util::trim(v).empty()) throw std::invalid_argument("Last name cannot be empty");
    lastName_ = Util::sanitize(v);
}

void Employee::setSalary(double v) {
    if (v < 0) throw std::invalid_argument("Salary cannot be negative");
    salary_ = v;
}

void Employee::setDetail(const std::string& v) { detail_ = Util::sanitize(v); }

std::vector<EmployeeDocument> Employee::getExpiringDocuments(const std::string& currentDate) const {
    std::vector<EmployeeDocument> expiring;
    for (const auto& doc : documents_) {
        if (!doc.expiryDate.empty() && doc.expiryDate <= currentDate) {
            expiring.push_back(doc);
        }
    }
    return expiring;
}

double Employee::calculatePay() const { return salary_ + getAllowance(); }

double Employee::calculatePay(double overtimeHours) const {
    if (overtimeHours < 0) overtimeHours = 0;
    return calculatePay() + overtimeHours * hourlyRate() * 1.5;
}

std::string Employee::displayProfile() const {
    std::string s;
    s += "ID        : " + id_ + "\n";
    s += "Name      : " + getFullName() + "\n";
    s += "Role      : " + getRoleName() + "\n";
    s += "Shift     : " + Types::toString(defaultShift_) + "\n";
    s += "Salary    : " + Util::money(salary_) + "\n";
    s += "Status    : " + Types::toString(status_) + "\n";
    s += "Monthly pay (with allowance): " + Util::money(calculatePay());
    return s;
}

std::string Employee::toCSV() const {
    return id_ + "," + getRoleName() + "," + firstName_ + "," + lastName_ + "," +
        Util::money(salary_) + "," + Types::toString(defaultShift_) + "," +
        Types::toString(status_) + "," + detail_;
}

double Manager::calculatePay() const { return getSalary() * 1.10 + getAllowance(); }

std::string Cook::displayProfile() const {
    return Employee::displayProfile() + "\n" + getDetailLabel() + ": " + getDetail();
}
std::string Manager::displayProfile() const {
    return Employee::displayProfile() + "\n" + getDetailLabel() + ": " + getDetail() +
        "\n(includes 10% performance bonus)";
}
std::string Attendant::displayProfile() const {
    return Employee::displayProfile() + "\n" + getDetailLabel() + ": " + getDetail();
}
std::string Mechanic::displayProfile() const {
    return Employee::displayProfile() + "\n" + getDetailLabel() + ": " + getDetail();
}

bool Cook::checkCertExpiry(const std::string& currentDate) const {
    const std::string& expiry = certExpiryDate_.empty() ? getDetail() : certExpiryDate_;
    if (expiry.empty()) return false;
    return currentDate <= expiry;
}

void Cook::assignKitchenStation(const std::string& station) {
    kitchenStation_ = Util::sanitize(station);
}

void Manager::approveLeave(LeaveRequest* leave, bool isApproved) const {
    if (!leave) throw std::invalid_argument("LeaveRequest cannot be null");
    leave->setStatus(isApproved ? LeaveStatus::Approved : LeaveStatus::Rejected);
}

void Manager::overrideShift(Roster* roster, const std::string& employeeId, const std::string& date,
        ShiftType newShiftType) const {
    if (!roster) throw std::invalid_argument("Roster cannot be null");
    roster->swapShift(employeeId, date, newShiftType);
}

void Attendant::updateWorkStation(const std::string& area) {
    workStationArea_ = Util::sanitize(area);
    setDetail(workStationArea_);
}

void Attendant::logCustomerFeedback(double rating) {
    if (rating < 0.0 || rating > 5.0) {
        throw std::invalid_argument("Customer rating must be between 0 and 5");
    }
    customerRating_ = rating;
}

void Mechanic::assignToolSet(const std::string& toolID) {
    toolSetID_ = Util::sanitize(toolID);
    setDetail(toolSetID_);
}

void Mechanic::logOvertime(double hours) {
    if (hours < 0.0) throw std::invalid_argument("Overtime hours cannot be negative");
    overtimeHours_ += hours;
}

std::unique_ptr<Employee> Employee::create(EmployeeRole role, const std::string& id,
        const std::string& first, const std::string& last,
        double salary, ShiftType shift,
        const std::string& detail, EmployeeStatus status) {
    switch (role) {
        case EmployeeRole::Cook:
            return std::make_unique<Cook>(id, first, last, salary, shift, detail, status);
        case EmployeeRole::Manager:
            return std::make_unique<Manager>(id, first, last, salary, shift, detail, status);
        case EmployeeRole::Attendant:
            return std::make_unique<Attendant>(id, first, last, salary, shift, detail, status);
        case EmployeeRole::Mechanic:
            return std::make_unique<Mechanic>(id, first, last, salary, shift, detail, status);
    }
    throw std::invalid_argument("Unknown role");
}

std::unique_ptr<Employee> Employee::fromCSV(const std::string& line) {
    auto f = Util::split(line, ',');
    if (f.size() < 7) throw std::invalid_argument("Bad employee record: " + line);
    double salary = 0;
    if (!Util::parseDouble(f[4], salary)) throw std::invalid_argument("Bad salary: " + f[4]);
    std::string detail = f.size() > 7 ? f[7] : "";
    return create(Types::parseEmployeeRole(f[1]), f[0], f[2], f[3], salary,
            Types::parseShift(f[5]), detail, Types::parseStatus(f[6]));
}


// ---------------- UML Alignment Additions ----------------
Employee::Employee(std::string id, std::string firstName, std::string lastName, double salary)
    : id_(std::move(id)),
      firstName_(std::move(firstName)),
      lastName_(std::move(lastName)),
      salary_(salary),
      defaultShift_(ShiftType::Morning),
      status_(EmployeeStatus::Active) {}

void Employee::updateProfile(const std::string& firstName, const std::string& lastName) {
  setFirstName(firstName);
  setLastName(lastName);
}

void Employee::updateProfile(double salary) { setSalary(salary); }

void Employee::updateStatus(const std::string& status, const std::string& /*reason*/) {
  status_ = Types::parseStatus(status);
}

Cook::Cook(std::string id, std::string fName, std::string lName, double salary, std::string certNo)
    : Employee(std::move(id), std::move(fName), std::move(lName), salary),
      foodSafetyCertNo_(std::move(certNo)) {}

Manager::Manager(std::string id, std::string fName, std::string lName, double salary,
                 std::string dept)
    : Employee(std::move(id), std::move(fName), std::move(lName), salary),
      departmentName_(std::move(dept)) {}

Attendant::Attendant(std::string id, std::string fName, std::string lName, double salary,
                     std::string area)
    : Employee(std::move(id), std::move(fName), std::move(lName), salary),
      workStationArea_(std::move(area)) {}

Mechanic::Mechanic(std::string id, std::string fName, std::string lName, double salary,
                   std::string toolID)
    : Employee(std::move(id), std::move(fName), std::move(lName), salary),
      toolSetID_(std::move(toolID)) {}

void Mechanic::logOvertime(double hours, const std::string& /*reason*/) {
  logOvertime(hours);
}
