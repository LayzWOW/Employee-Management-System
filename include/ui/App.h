/*****************************************************************
 * Class    : App
 * Module   : User Interface (controller)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : App owns the manager objects (composition) and the
 *            Screen objects, and switches between pages.
 *****************************************************************/
#pragma once
#include <memory>
#include <string>
#include <vector>

#include <ftxui/component/screen_interactive.hpp>

#include "core/Attendance.h"
#include "core/AuditLog.h"
#include "core/Auth.h"
#include "core/EmployeeManager.h"
#include "core/Leave.h"
#include "core/Performance.h"
#include "core/Roster.h"
#include "core/Settings.h"

class Screen;

enum class Page {
    Login = 0,
    Menu,
    Employees,
    Shifts,
    Reports,
    Leave,
    Performance,
    Settings
};

class App {
    public:
    explicit App(const std::string &dataDir);
    ~App();

    int run();
    void navigate(Page page);
    void logout();
    void quit();

    AuthManager &auth() { return auth_; }
    EmployeeManager &employees() { return employees_; }
    Roster &roster() { return roster_; }
    LeaveManager &leave() { return leave_; }
    AttendanceManager &attendance() { return attendance_; }
    SettingsManager &settings() { return settings_; }
    PerformanceManager &performance() { return performance_; }
    AuditLogger &audit() { return audit_; }
    const std::string &dataDir() const { return dataDir_; }

    private:
    std::string dataDir_;
    AuthManager auth_;
    EmployeeManager employees_;
    Roster roster_;
    LeaveManager leave_;
    AttendanceManager attendance_;
    SettingsManager settings_;
    PerformanceManager performance_;
    AuditLogger audit_;
    ftxui::ScreenInteractive screen_;
    std::vector<std::unique_ptr<Screen>> screens_;
    int page_ = 0;
    bool showHelp_ = false;
};
