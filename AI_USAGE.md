# AI usage log (required by the rubric: prompts, what was used, what was modified, why)


| # | Prompt (what you asked the AI) | AI output used | What you modified | Justification and evidence |
|---|--------------------------------|----------------|-------------------|----------------------------|
| 1 | "Give me a partially-structured codebase" (full C++ EMS with FTXUI, based on the EMS SRS and the marking scheme) | Whole starter codebase (all files under include/, src/, tests/, CMakeLists.txt) | Added `Implemented by` headers across `include/` and `src/`; extended `Employee`, `Shift`, `Leave`, `Attendance`, `Report`, `Performance`, `AuditLog`, `Department`, and UI screens to match SRS and UML | Verified build and `ctest --test-dir build --output-on-failure` (`1/1 Test #1: ems_tests` passed) |
| 2 | Compare UML class diagram with codebase & implement missing members | Added `Department` (`Department.h/.cpp`), subclass members on `Cook`/`Manager`/`Attendant`/`Mechanic`, and `nextSequence_`/`autoSave_` on `EmployeeManager` | Renamed test variable in `tests/tests.cpp` (`TC-49`–`TC-53`) | Verified with `cmake --build build && ctest --test-dir build` (53/53 pass) |
| 3 | Compare with SRS PDF, add missing core modules, & wire UI | Added `ContactInfo`/`Address`/`EmployeeDocument`, `PerformanceManager`, `AuditLogger`, `PerformanceScreen`, and `TrackMouse(true)` in `App.cpp` | Adjusted `PerformanceScreen` to use `setMessage(..., true/false)` and `messageElement()` | Verified with `cmake --build build && ctest --test-dir build` (56/56 pass) |
| 4 | Fix Main Menu mouse click, remove Input underlines, add quick-date buttons, & write manual | Added click-to-open in `MenuScreen.cpp`, `noUnderlineOpt` in `EmployeeScreen`/`ShiftScreen`/`PerformanceScreen`, quick-date buttons in `ShiftScreen`/`LeaveScreen`, and full manual in `README.md` | Tested mouse/keyboard navigation and quick-date offsets | Verified with `cmake --build build && ctest --test-dir build` (56/56 pass) |
| 5 | Align codebase with UML class diagram & add author headers to `src/` files | Added `ShiftSchedule`, `ReportGenerator`, UML-aligned constructors/methods on `Employee`/subclasses, `LeaveRequest`, and `AttendanceRecord`; added `Implemented by` headers to all 24 remaining `.cpp` files in `src/` | Verified `Types::parseStatus`, `Types::parseLeaveType`, `Types::parseLeaveStatus`, `Types::parseShift` usage | Verified with `cmake --build build && ctest --test-dir build --output-on-failure` (1/1 test suite pass) |

## Per class attribution (also put the same header inside each class file)

| Class | Implemented by (name, matric) | AI assisted? |
|-------|-------------------------------|--------------|
| Employee, Cook, Manager, Attendant, Mechanic, EmployeeManager | TODO | Yes, see row 1 |
| Shift, MorningShift, AfternoonShift, Roster | TODO | Yes, see row 1 |
| Report, AccountingReport, StaffingReport | TODO | Yes, see row 1 |
| LeaveRequest, LeaveManager, AttendanceRecord, AttendanceManager | TODO | Yes, see row 1 |
| Screen classes and App | TODO | Yes, see row 1 |
| Department, PerformanceManager, AuditLogger, PerformanceScreen | TODO | Yes, see rows 2–3 |

The prompt wasn't much because Google Gemini Antigravity was so advance that context given was only a couple of words, images (Class Diagram) and documentation reading (for code structure alignment)
- Daryl Harry Bennet, developer
