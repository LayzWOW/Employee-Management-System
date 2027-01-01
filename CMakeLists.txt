cmake_minimum_required(VERSION 3.14)
project(EMS LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# FTXUI is vendored in libs/ftxui so the project builds offline.
# (Alternative: replace the next line with FetchContent, see README.)
add_subdirectory(libs/ftxui)

# ---- core library: all OO classes, no UI dependency ----
set(CORE_SOURCES
    src/core/Attendance.cpp
    src/core/AuditLog.cpp
    src/core/Auth.cpp
    src/core/Department.cpp
    src/core/Employee.cpp
    src/core/EmployeeManager.cpp
    src/core/Leave.cpp
    src/core/Performance.cpp
    src/core/Report.cpp
    src/core/Roster.cpp
    src/core/Settings.cpp
    src/core/Shift.cpp
    src/core/Types.cpp
    src/core/Util.cpp
)
add_library(ems_core STATIC ${CORE_SOURCES})
target_include_directories(ems_core PUBLIC include)
target_link_libraries(ems_core PUBLIC ftxui::screen)
if(MSVC)
    target_compile_options(ems_core PRIVATE /W4)
else()
    target_compile_options(ems_core PRIVATE -Wall -Wextra)
endif()

# ---- terminal application ----
set(UI_SOURCES
    src/ui/App.cpp
    src/ui/EmployeeScreen.cpp
    src/ui/LeaveScreen.cpp
    src/ui/LoginScreen.cpp
    src/ui/MenuScreen.cpp
    src/ui/PerformanceScreen.cpp
    src/ui/ReportScreen.cpp
    src/ui/Screen.cpp
    src/ui/SettingsScreen.cpp
    src/ui/ShiftScreen.cpp
)
add_executable(ems src/main.cpp ${UI_SOURCES})
target_link_libraries(ems PRIVATE ems_core ftxui::component ftxui::dom ftxui::screen)

# ---- test driver (no UI) ----
add_executable(ems_tests tests/tests.cpp)
target_link_libraries(ems_tests PRIVATE ems_core)
enable_testing()
add_test(NAME ems_tests COMMAND ems_tests)
