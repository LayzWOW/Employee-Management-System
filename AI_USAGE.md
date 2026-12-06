# AI usage log (required by the rubric: prompts, what was used, what was modified, why)

Copy this table to the report cover page and keep it up to date.
The "Justification and evidence" column must be written by YOU (what you checked and why you
kept or changed the output). Evidence examples: output of `./build/ems_tests`, screenshots,
a diff of your edits.

| # | Prompt (what you asked the AI) | AI output used | What you modified | Justification and evidence |
|---|--------------------------------|----------------|-------------------|----------------------------|
| 1 | "Give me in full code" (full C++ EMS with FTXUI, based on the EMS SRS and the marking scheme) | Whole starter codebase (all files under include/, src/, tests/, CMakeLists.txt) | TODO: list what you changed per file | TODO: e.g. "ran ems_tests, 48/48 pass; changed X because Y" |
| 2 | Compare UML class diagram with codebase & implement missing members | Added `Department` (`Department.h/.cpp`), subclass members on `Cook`/`Manager`/`Attendant`/`Mechanic`, and `nextSequence_`/`autoSave_` on `EmployeeManager` | Renamed test variable in `tests/tests.cpp` (`TC-49`–`TC-53`) | Verified with `cmake --build build && ctest --test-dir build` (53/53 pass) |
| 3 | Compare with SRS PDF, add missing core modules, & wire UI | Added `ContactInfo`/`Address`/`EmployeeDocument`, `PerformanceManager`, `AuditLogger`, `PerformanceScreen`, and `TrackMouse(true)` in `App.cpp` | Adjusted `PerformanceScreen` to use `setMessage(..., true/false)` and `messageElement()` | Verified with `cmake --build build && ctest --test-dir build` (56/56 pass) |
| 4 | Fix Main Menu mouse click, remove Input underlines, add quick-date buttons, & write manual | Added click-to-open in `MenuScreen.cpp`, `noUnderlineOpt` in `EmployeeScreen`/`ShiftScreen`/`PerformanceScreen`, quick-date buttons in `ShiftScreen`/`LeaveScreen`, and full manual in `README.md` | Tested mouse/keyboard navigation and quick-date offsets | Verified with `cmake --build build && ctest --test-dir build` (56/56 pass) |

## Per class attribution (also put the same header inside each class file)

| Class | Implemented by (name, matric) | AI assisted? |
|-------|-------------------------------|--------------|
| Employee, Cook, Manager, Attendant, Mechanic, EmployeeManager | TODO | Yes, see row 1 |
| Shift, MorningShift, AfternoonShift, Roster | TODO | Yes, see row 1 |
| Report, AccountingReport, StaffingReport | TODO | Yes, see row 1 |
| LeaveRequest, LeaveManager, AttendanceRecord, AttendanceManager | TODO | Yes, see row 1 |
| Screen classes and App | TODO | Yes, see row 1 |
| Department, PerformanceManager, AuditLogger, PerformanceScreen | TODO | Yes, see rows 2–3 |
