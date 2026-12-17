/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Report.cpp
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Report.h"

#include <iomanip>
#include <sstream>

#include "core/Util.h"

static const EmployeeRole kRoles[] = {EmployeeRole::Cook, EmployeeRole::Manager,
                                      EmployeeRole::Attendant,
                                      EmployeeRole::Mechanic};
static const ShiftType kShifts[] = {ShiftType::Morning, ShiftType::Afternoon};

static std::string pad(const std::string &s, size_t width) {
    return s.size() >= width ? s : s + std::string(width - s.size(), ' ');
}

void Report::exportCSV(const std::string &path) const {
    Util::writeLines(path, toCSVRows());
}

// ---------------- AccountingReport ----------------
double AccountingReport::getTotalPayroll() const {
    double total = 0;
    for (const Employee *e : employees_.getActiveEmployees())
        total += e->calculatePay();
    return total;
}

double AccountingReport::getPayrollByRole(EmployeeRole role) const {
    double total = 0;
    for (const Employee *e : employees_.getActiveEmployees())
        if (e->getRole() == role)
            total += e->calculatePay();
    return total;
}

double AccountingReport::getPayrollByShift(ShiftType shift) const {
    double total = 0;
    for (const Employee *e : employees_.getActiveEmployees())
        if (e->getDefaultShift() == shift)
            total += e->calculatePay();
    return total;
}

std::vector<std::string> AccountingReport::generate() const {
    std::vector<std::string> out;
    out.push_back("=== " + title() + " ===");
    out.push_back(pad("ID", 11) + pad("Name", 18) + pad("Role", 11) +
                  pad("Shift", 11) + "Monthly pay");
    for (const Employee *e : employees_.getActiveEmployees())
        out.push_back(pad(e->getId(), 11) + pad(e->getFullName(), 18) +
                      pad(e->getRoleName(), 11) +
                      pad(Types::toString(e->getDefaultShift()), 11) +
                      Util::money(e->calculatePay()));
    out.push_back("Total gross payroll: " + Util::money(getTotalPayroll()));
    out.push_back("--- Payroll by role ---");
    for (EmployeeRole r : kRoles)
        out.push_back("  " + pad(Types::toString(r), 11) +
                      Util::money(getPayrollByRole(r)));
    out.push_back("--- Payroll by shift ---");
    for (ShiftType s : kShifts)
        out.push_back("  " + pad(Types::toString(s), 11) +
                      Util::money(getPayrollByShift(s)));
    return out;
}

std::vector<std::string> AccountingReport::toCSVRows() const {
    std::vector<std::string> rows;
    rows.push_back("EmployeeID,Name,Role,Shift,MonthlyPay");
    for (const Employee *e : employees_.getActiveEmployees())
        rows.push_back(e->getId() + "," + e->getFullName() + "," +
                       e->getRoleName() + "," +
                       Types::toString(e->getDefaultShift()) + "," +
                       Util::money(e->calculatePay()));
    rows.push_back("TOTAL,,,," + Util::money(getTotalPayroll()));
    for (EmployeeRole r : kRoles)
        rows.push_back("BY_ROLE," + Types::toString(r) + ",,," +
                       Util::money(getPayrollByRole(r)));
    for (ShiftType s : kShifts)
        rows.push_back("BY_SHIFT," + Types::toString(s) + ",,," +
                       Util::money(getPayrollByShift(s)));
    return rows;
}

// ---------------- StaffingReport ----------------
int StaffingReport::getHeadcount() const {
    return static_cast<int>(employees_.getActiveEmployees().size());
}

int StaffingReport::getHeadcountByRole(EmployeeRole role) const {
    int n = 0;
    for (const Employee *e : employees_.getActiveEmployees())
        if (e->getRole() == role)
            ++n;
    return n;
}

int StaffingReport::getHeadcountByShift(ShiftType shift) const {
    int n = 0;
    for (const Employee *e : employees_.getActiveEmployees())
        if (e->getDefaultShift() == shift)
            ++n;
    return n;
}

int StaffingReport::getMatrixCount(EmployeeRole role, ShiftType shift) const {
    int n = 0;
    for (const Employee *e : employees_.getActiveEmployees())
        if (e->getRole() == role && e->getDefaultShift() == shift)
            ++n;
    return n;
}

std::vector<std::string> StaffingReport::generate() const {
    std::vector<std::string> out;
    out.push_back("=== " + title() + " ===");
    out.push_back("Total active headcount: " + std::to_string(getHeadcount()));
    out.push_back("--- By role ---");
    for (EmployeeRole r : kRoles)
        out.push_back("  " + pad(Types::toString(r), 11) +
                      std::to_string(getHeadcountByRole(r)));
    out.push_back("--- By shift ---");
    for (ShiftType s : kShifts)
        out.push_back("  " + pad(Types::toString(s), 11) +
                      std::to_string(getHeadcountByShift(s)));
    out.push_back("--- Role x Shift matrix ---");
    out.push_back("  " + pad("", 11) + pad("Morning", 11) + "Afternoon");
    for (EmployeeRole r : kRoles)
        out.push_back(
            "  " + pad(Types::toString(r), 11) +
            pad(std::to_string(getMatrixCount(r, ShiftType::Morning)), 11) +
            std::to_string(getMatrixCount(r, ShiftType::Afternoon)));
    return out;
}

std::vector<std::string> StaffingReport::toCSVRows() const {
    std::vector<std::string> rows;
    rows.push_back("Section,Key,Morning,Afternoon,Total");
    rows.push_back("HEADCOUNT,All,,," + std::to_string(getHeadcount()));
    for (EmployeeRole r : kRoles)
        rows.push_back("MATRIX," + Types::toString(r) + "," +
                       std::to_string(getMatrixCount(r, ShiftType::Morning)) +
                       "," +
                       std::to_string(getMatrixCount(r, ShiftType::Afternoon)) +
                       "," + std::to_string(getHeadcountByRole(r)));
    rows.push_back("BY_SHIFT,All," +
                   std::to_string(getHeadcountByShift(ShiftType::Morning)) +
                   "," +
                   std::to_string(getHeadcountByShift(ShiftType::Afternoon)) +
                   "," + std::to_string(getHeadcount()));
    return rows;
}

// ---------------- ReportGenerator ----------------
ReportGenerator::ReportGenerator(std::string repID, std::string type)
    : reportID_(std::move(repID)), reportType_(std::move(type)),
      exportFormat_("CSV") {}

std::string ReportGenerator::generateAccountingReport(
    const std::vector<Employee *> &employees) const {
    return generateAccountingReport(employees, "");
}

std::string ReportGenerator::generateAccountingReport(
    const std::vector<Employee *> &employees,
    const std::string &shiftFilter) const {
    std::ostringstream oss;
    double total = 0.0;
    for (const auto *e : employees) {
        if (!e || !e->isActive())
            continue;
        if (!shiftFilter.empty() &&
            Types::toString(e->getDefaultShift()) != shiftFilter)
            continue;
        total += e->calculatePay();
    }
    oss << "Accounting Report (" << reportID_
        << "): Total Payroll = " << std::fixed << std::setprecision(2) << total;
    return oss.str();
}

std::string ReportGenerator::generateStaffingReport(
    const std::vector<Employee *> &employees) const {
    int activeCount = 0;
    for (const auto *e : employees) {
        if (e && e->isActive())
            ++activeCount;
    }
    return "Staffing Report (" + reportID_ +
           "): Active Headcount = " + std::to_string(activeCount);
}

void ReportGenerator::exportReport(const std::string &format) {
    exportFormat_ = format;
}
