/*****************************************************************
 * Test driver (no UI): exercises every core class and prints PASS/FAIL
 * Run with:  ./build/ems_tests
 * Test cases are numbered so they can be copied into the report.
 * Created by Daryl, Izza, Antigravity
 *****************************************************************/
#include <filesystem>
#include <iostream>
#include <memory>

#include "core/Attendance.h"
#include "core/AuditLog.h"
#include "core/Auth.h"
#include "core/Department.h"
#include "core/Employee.h"
#include "core/EmployeeManager.h"
#include "core/Leave.h"
#include "core/Performance.h"
#include "core/Report.h"
#include "core/Roster.h"
#include "core/Shift.h"
#include "core/Util.h"

static int g_pass = 0, g_fail = 0;

static void check(const std::string &id, const std::string &name, bool ok) {
    std::cout << (ok ? "[PASS] " : "[FAIL] ") << id << "  " << name << "\n";
    ok ? ++g_pass : ++g_fail;
}

template <typename F> static bool throws(F f) {
    try {
        f();
    } catch (const std::exception &) {
        return true;
    }
    return false;
}

int main() {
    const std::string dir = "test_data";
    std::filesystem::remove_all(dir);

    AuthManager auth(dir + "/users.csv");
    auth.seedDefaults();
    EmployeeManager emp(dir + "/employees.csv");
    emp.seedDefaults();
    Roster roster(emp, dir + "/roster.csv");
    LeaveManager leave(emp, dir + "/leave.csv");
    AttendanceManager att(emp, roster, dir + "/attendance.csv");

    std::cout << "---- Login (shared) ----\n";
    check("TC-01", "Login admin/admin123 succeeds",
          auth.login("admin", "admin123") && auth.canManage());
    check("TC-02", "Login with wrong password fails",
          !auth.login("admin", "wrong") && !auth.isLoggedIn());
    check("TC-03", "Staff cannot manage",
          auth.login("staff", "staff123") && !auth.canManage());

    std::cout << "---- Employee Management ----\n";
    check("TC-04", "Seed data creates 6 employees", emp.count() == 6);
    Employee &e = emp.addEmployee("Zara", "Lee", 2000, EmployeeRole::Cook,
                                  ShiftType::Morning, "2027-12-31");
    check("TC-05", "Add employee generates sequential ID EMP-10007",
          e.getId() == "EMP-10007");
    check("TC-06", "Add employee with empty name is rejected", throws([&] {
              emp.addEmployee("", "Lee", 2000, EmployeeRole::Cook,
                              ShiftType::Morning);
          }));
    check("TC-07", "Add employee with negative salary is rejected", throws([&] {
              emp.addEmployee("A", "B", -5, EmployeeRole::Cook,
                              ShiftType::Morning);
          }));
    emp.modifyEmployee("EMP-10007", "", "", 2200, "");
    check("TC-08", "Modify salary only keeps the name",
          emp.findEmployee("EMP-10007")->getSalary() == 2200 &&
              emp.findEmployee("EMP-10007")->getFirstName() == "Zara");
    check("TC-09", "Find by ID and by full name return the same object",
          emp.findEmployee("EMP-10007") == emp.findEmployee("Zara", "Lee"));
    emp.terminateEmployee("EMP-10007");
    check("TC-10", "Terminate is a soft delete (record kept, not active)",
          emp.findEmployee("EMP-10007") != nullptr &&
              !emp.findEmployee("EMP-10007")->isActive() &&
              emp.getActiveEmployees().size() == 6);
    check("TC-11", "Terminating an unknown ID is rejected",
          throws([&] { emp.terminateEmployee("EMP-99999"); }));
    check("TC-12", "Modifying a terminated employee is rejected",
          throws([&] { emp.modifyEmployee("EMP-10007", "X", "", -1, ""); }));

    std::cout << "---- Polymorphism / overloading ----\n";
    std::unique_ptr<Employee> cook =
        std::make_unique<Cook>("T1", "A", "B", 2000, ShiftType::Morning);
    std::unique_ptr<Employee> mgr =
        std::make_unique<Manager>("T2", "C", "D", 2000, ShiftType::Morning);
    check("TC-13", "Cook pay = salary + 100 allowance",
          cook->calculatePay() == 2100.0);
    check("TC-14", "Manager override pay = salary x1.10 + 500",
          mgr->calculatePay() == 2700.0);
    check("TC-15", "Overload calculatePay(overtime) adds 1.5x rate",
          cook->calculatePay(16) == 2100.0 + 16 * (2000.0 / 160.0) * 1.5);
    check("TC-16", "Base pointer calls the subclass role",
          cook->getRole() == EmployeeRole::Cook &&
              mgr->getRole() == EmployeeRole::Manager);
    check("TC-17", "Employee CSV round trip keeps the subclass",
          Employee::fromCSV(mgr->toCSV())->getRole() == EmployeeRole::Manager);
    check("TC-18", "Shift subclasses override name and start time",
          Shift::create(ShiftType::Morning)->getStartTime() == "06:00" &&
              Shift::create(ShiftType::Afternoon)->getName() == "Afternoon");

    std::cout << "---- Shift Scheduling ----\n";
    roster.assignShift("EMP-10001", "2026-12-07", ShiftType::Morning);
    check("TC-19", "Assign a shift",
          roster.getShift("EMP-10001", "2026-12-07") == ShiftType::Morning);
    check(
        "TC-20", "Second shift on the same day is rejected (single shift rule)",
        throws([&] {
            roster.assignShift("EMP-10001", "2026-12-07", ShiftType::Afternoon);
        }));
    roster.swapShift("EMP-10001", "2026-12-07", ShiftType::Afternoon);
    check("TC-21", "Swap moves the employee to the afternoon",
          roster.getShift("EMP-10001", "2026-12-07") == ShiftType::Afternoon);
    roster.assignShift("EMP-10004", "2026-12-08", "2026-12-10",
                       ShiftType::Morning);
    check("TC-22", "Range overload assigns 3 days",
          roster.getShift("EMP-10004", "2026-12-10").has_value() &&
              roster.getShift("EMP-10004", "2026-12-08").has_value());
    check("TC-23", "Invalid date is rejected", throws([&] {
              roster.assignShift("EMP-10004", "2026-02-30", ShiftType::Morning);
          }));
    check("TC-24", "Range with a conflict assigns nothing (all or nothing)",
          throws([&] {
              roster.assignShift("EMP-10004", "2026-12-10", "2026-12-12",
                                 ShiftType::Afternoon);
          }) &&
              !roster.getShift("EMP-10004", "2026-12-11").has_value());
    check("TC-25", "Coverage warning when no Cook is on the morning shift",
          !roster.coverageWarnings("2026-12-08").empty());
    roster.assignShift("EMP-10002", "2026-12-09", ShiftType::Afternoon);
    bool noAfternoonWarning = true;
    for (const auto &w : roster.coverageWarnings("2026-12-09"))
        if (w.find("Afternoon") != std::string::npos)
            noAfternoonWarning = false;
    check("TC-26", "No afternoon warning once a Cook is scheduled",
          noAfternoonWarning);

    std::cout << "---- Leave ----\n";
    LeaveRequest &lr = leave.submitRequest("EMP-10001", LeaveType::Annual,
                                           "2026-12-14", "2026-12-16");
    check("TC-27", "Submit leave creates LV-001 as Pending",
          lr.getId() == "LV-001" && lr.getStatus() == LeaveStatus::Pending);
    check("TC-28", "Overlapping request is rejected", throws([&] {
              leave.submitRequest("EMP-10001", LeaveType::Sick, "2026-12-15",
                                  "2026-12-15");
          }));
    check("TC-29", "End before start is rejected", throws([&] {
              leave.submitRequest("EMP-10002", LeaveType::Annual, "2026-12-20",
                                  "2026-12-18");
          }));
    check("TC-30", "Annual request above the 14 day balance is rejected",
          throws([&] {
              leave.submitRequest("EMP-10002", LeaveType::Annual, "2027-01-01",
                                  "2027-01-20");
          }));
    leave.approveRequest("LV-001", roster);
    check("TC-31", "Approve deducts 3 days from the balance",
          leave.getAnnualBalance("EMP-10001") == 11);
    check("TC-32", "Approved leave blocks scheduling on those dates",
          throws([&] {
              roster.assignShift("EMP-10001", "2026-12-15", ShiftType::Morning);
          }));
    check("TC-33", "Approving twice is rejected",
          throws([&] { leave.approveRequest("LV-001", roster); }));
    leave.submitRequest("EMP-10002", LeaveType::Sick, "2026-12-01",
                        "2026-12-01");
    leave.rejectRequest("LV-002");
    check("TC-34", "Reject sets the status to Rejected",
          leave.findRequest("LV-002")->getStatus() == LeaveStatus::Rejected);

    std::cout << "---- Attendance ----\n";
    AttendanceRecord &on = att.clockIn("EMP-10005", "2026-12-07", "06:05");
    check("TC-35", "Clock in within 10 minutes is not late", !on.isLate());
    att.clockOut("EMP-10005", "2026-12-07", "16:05");
    check("TC-36", "10 hour day gives 2 hours overtime",
          att.getTotalOvertime("EMP-10005") == 2.0);
    check("TC-37", "Clock in 20 minutes after the shift start is Late",
          att.clockIn("EMP-10006", "2026-12-07", "06:20").isLate());
    check("TC-38", "Double clock in is rejected",
          throws([&] { att.clockIn("EMP-10006", "2026-12-07", "07:00"); }));
    check("TC-39", "Clock in during approved leave is rejected",
          throws([&] { att.clockIn("EMP-10001", "2026-12-15", "14:00"); }));
    check("TC-40", "Bad time format is rejected",
          throws([&] { att.clockIn("EMP-10003", "2026-12-07", "6am"); }));

    std::cout << "---- Reports ----\n";
    AccountingReport acc(emp);
    StaffingReport staff(emp);
    double expected = 0;
    for (const Employee *x : emp.getActiveEmployees())
        expected += x->calculatePay();
    check("TC-41", "Accounting total equals the sum of all active pay",
          acc.getTotalPayroll() == expected);
    check("TC-42", "Role totals add up to the grand total",
          acc.getPayrollByRole(EmployeeRole::Cook) +
                  acc.getPayrollByRole(EmployeeRole::Manager) +
                  acc.getPayrollByRole(EmployeeRole::Attendant) +
                  acc.getPayrollByRole(EmployeeRole::Mechanic) ==
              acc.getTotalPayroll());
    check("TC-43", "Terminated employees are excluded from headcount",
          staff.getHeadcount() == 6);
    check("TC-44", "Matrix: 1 Cook on the morning and 1 on the afternoon",
          staff.getMatrixCount(EmployeeRole::Cook, ShiftType::Morning) == 1 &&
              staff.getMatrixCount(EmployeeRole::Cook, ShiftType::Afternoon) ==
                  1);
    const Report *base = &acc; // polymorphic call through the base class
    check("TC-45", "Base Report pointer calls the AccountingReport override",
          base->title() == "Employee Accounting Report");
    acc.exportCSV(dir + "/exports/accounting.csv");
    check("TC-46", "CSV export writes the file",
          Util::fileExists(dir + "/exports/accounting.csv"));

    std::cout << "---- Persistence ----\n";
    EmployeeManager emp2(dir + "/employees.csv");
    emp2.load();
    check("TC-47", "Employees reload from disk (7 records incl. terminated)",
          emp2.count() == 7);
    Roster roster2(emp2, dir + "/roster.csv");
    roster2.load();
    check("TC-48", "Roster reloads from disk",
          roster2.getShift("EMP-10001", "2026-12-07") == ShiftType::Afternoon);

    std::cout << "---- Department & UML Subclass Features ----\n";
    Department dept("DEPT-01", "Kitchen", "Level 1", 20000.0);
    auto active = emp2.getActiveEmployees();
    if (!active.empty())
        dept.addMember(active[0]);
    check("TC-49", "Department headcount reflects added member",
          dept.getDepartmentHeadcount() == 1);
    check("TC-50", "Department payroll equals member pay",
          !active.empty() &&
              dept.getDepartmentPayroll() == active[0]->calculatePay());
    if (!active.empty())
        dept.removeMember(active[0]->getId());
    check("TC-51", "Department removeMember updates headcount",
          dept.getDepartmentHeadcount() == 0);

    Cook umlCook("C-1", "Gordon", "Ramsay", 3000.0, ShiftType::Morning,
                 "2027-01-01");
    umlCook.assignKitchenStation("Grill");
    check("TC-52", "Cook cert expiry and station",
          umlCook.checkCertExpiry("2026-12-06") &&
              umlCook.getKitchenStation() == "Grill");

    Mechanic mech("M-1", "Bob", "Builder", 2500.0, ShiftType::Afternoon);
    mech.assignToolSet("TS-99");
    mech.logOvertime(4.5);
    check("TC-53", "Mechanic toolset and overtime",
          mech.getToolSetID() == "TS-99" && mech.getOvertimeHours() == 4.5);

    std::cout << "---- SRS Contact, Docs, Performance, Audit ----\n";
    umlCook.setContactInfo(
        {"gordon@example.com", "0123456789", "Jane", "0198765432"});
    umlCook.setAddress({"123 Main St", "Kuching", "Sarawak", "93000", "MY"});
    umlCook.addDocument({"DOC-1", "food_cert.pdf", "PDF", "2026-12-01"});
    check("TC-54", "Contact, Address, and expiring documents",
          umlCook.getContactInfo().personalEmail == "gordon@example.com" &&
              umlCook.getAddress().city == "Kuching" &&
              umlCook.getExpiringDocuments("2026-12-06").size() == 1);

    PerformanceManager perf;
    auto &inc = perf.logIncident("C-1", "2026-12-06", "Late arrival",
                                 WarningLevel::Verbal);
    perf.acknowledgeIncident(inc.incidentId, "/docs/ack1.pdf");
    perf.submitReview("C-1", "2026-Annual", "MGR-1", 92.5, "Great food safety");
    check("TC-55", "Disciplinary incident & performance review",
          perf.getIncidentsFor("C-1").size() == 1 &&
              perf.getIncidentsFor("C-1")[0]->acknowledged &&
              perf.getReviewsFor("C-1").size() == 1);

    AuditLogger audit(dir + "/audit.csv");
    audit.log("admin", "UPDATE", "C-1", "3000", "3500");
    audit.save();
    check("TC-56", "AuditLogger records and saves mutation",
          audit.getEntries().size() == 1 &&
              Util::fileExists(dir + "/audit.csv"));

    // TC-57: Salted SHA-256 hashing, password policy, and lockout
    AuthManager secAuth(dir + "/sec_users.json");
    secAuth.seedDefaults();
    std::string regErr;
    bool weakRejected =
        !secAuth.registerUser("bob", "short", UserRole::Staff, "", &regErr);
    bool strongOk = secAuth.registerUser("bob", "SecurePass1", UserRole::Staff,
                                         "", &regErr);
    bool hashStored =
        secAuth.describeUsers().back().find("sha256$") != std::string::npos;
    for (int i = 0; i < 5; ++i)
        secAuth.login("bob", "WrongPass1");
    int lockSecs = 0;
    bool lockedOut = secAuth.isLockedOut("bob", &lockSecs) && lockSecs > 0;
    check("TC-57", "Auth hashing, password policy, and lockout",
          weakRejected && strongOk && hashStored && lockedOut);

    // TC-58: AuditLogger::load() across sessions & atomic .bak backup
    audit.log("admin", "CREATE", "C-2", "", "new");
    audit.save();
    AuditLogger audit2(dir + "/audit.csv");
    audit2.load();
    check("TC-58", "AuditLogger load() & atomic .bak backup",
          audit2.getEntries().size() == 2 &&
              Util::fileExists(dir + "/audit.csv.bak"));

    // TC-59: Cascading cleanup on termination
    EmployeeManager termEmpMgr(dir + "/term_emp.csv");
    auto &termCook =
        termEmpMgr.addEmployee("Gordon", "Ramsay", 3500, EmployeeRole::Cook,
                               ShiftType::Morning, "2027-01-01");
    LeaveManager termLeave(termEmpMgr, dir + "/term_leave.csv");
    termLeave.submitRequest(termCook.getId(), LeaveType::Annual, "2026-12-20",
                            "2026-12-21");
    Roster termRoster(termEmpMgr, dir + "/term_roster.csv");
    termRoster.assignShift(termCook.getId(), "2026-12-25", ShiftType::Morning);
    int cancelledLeaves = termLeave.cancelPendingForEmployee(termCook.getId());
    int removedShifts = termRoster.removeFutureAssignmentsForEmployee(
        termCook.getId(), "2026-12-20");
    check("TC-59", "Cascading cleanup cancels pending leaves and future shifts",
          cancelledLeaves == 1 && removedShifts == 1);

    std::cout << "\nResult: " << g_pass << " passed, " << g_fail << " failed\n";
    std::filesystem::remove_all(dir);
    return g_fail == 0 ? 0 : 1;
}
