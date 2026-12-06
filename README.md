# Employee Management System (EMS) — Complete User Manual

This manual provides a complete, step-by-step walkthrough for all three user roles in EMS: **Admin**, **Manager**, and **Staff**.

---

## 1. Building, Running & Testing

Prebuilt binaries (when available) are placed in `dist/` (for example, `dist/linux/ems`).

### Linux & macOS

Prerequisites: CMake (3.14+), a C++17 compiler (`g++` or `clang++` — on macOS, install Xcode Command Line Tools via `xcode-select --install`).

From the project root:

```bash
cmake -B build
cmake --build build
./build/ems
```

Run the automated test suite:

```bash
ctest --test-dir build --output-on-failure
```

### Windows

Prerequisites: CMake (3.14+) and either **Visual Studio 2019/2022** (with the "Desktop development with C++" workload) or **MinGW-w64** (e.g., via MSYS2).

#### Option A: Visual Studio (MSVC)

From the project root (in PowerShell or Command Prompt):

```powershell
cmake -B build
cmake --build build --config Release
.\build\Release\ems.exe
```

Run the automated test suite:

```powershell
ctest --test-dir build -C Release --output-on-failure
```

#### Option B: MinGW-w64 / Ninja

From the project root:

```powershell
cmake -B build -G "MinGW Makefiles"
cmake --build build
.\build\ems.exe
```

Run the automated test suite:

```powershell
ctest --test-dir build --output-on-failure
```

---

## 2. Logging In & General Navigation

1. Launch `./build/ems` to open the **Login** screen.
2. Enter your **Username** and **Password**, then press **Enter** or click **Login**.
   - On first run, default accounts and sample employees are seeded automatically in `data/`.
3. **Navigation**:
   - **Mouse**: Left-click any item on the **Main Menu** to open it immediately, or click any button/tab/radio option.
   - **Keyboard**: Use **Up/Down** arrows and **Enter** on menus; **Tab** / **Shift+Tab** between fields.
   - **Back**: Press **Esc** or click **Back** on any screen to return to the Main Menu.

---

## 3. Role Permissions Overview

| Module | Admin | Manager | Staff |
| :--- | :---: | :---: | :---: |
| **Employee Management** | Full | Full | — |
| **Shift Scheduling** | Full | Full | — |
| **Reports** | Full | Full | — |
| **Leave & Attendance** | Full (all staff + approve/reject) | Full (all staff + approve/reject) | Self only (submit leave, clock in/out, view own records) |
| **Performance & Audit** | Full | Full | — |
| **Settings** | Full | Full | Full |

---

## 4. Walkthrough for **Staff**

1. **Log in** with a Staff account. Your Main Menu shows **Leave & Attendance**, **Settings**, and **Logout**.
2. **Clock In / Clock Out**:
   - Open **Leave & Attendance**.
   - Your `Employee ID` is used automatically.
   - Click **Clock In** at the start of your shift (arriving >10 minutes after shift start is flagged as `Late`).
   - Click **Clock Out** at the end of your shift (hours beyond 8 hours are recorded as `Overtime`).
   - Click **My Records** to view your attendance history.
3. **Submit a Leave Request**:
   - Select **Leave type**: `Annual`, `Sick`, or `Unpaid`.
   - Set **Start date** and **End date** using the quick-date buttons (`Today`, `-1d`, `+1d`) or by typing `YYYY-MM-DD`.
   - Click **Submit Leave**. Your request appears in the list with status `Pending` (annual leave balance is 14 days/year).
4. **Settings**:
   - Open **Settings** from the Main Menu to change the UI color theme.

---

## 5. Walkthrough for **Manager**

Managers have access to all operational modules from the Main Menu:

### A. Employee Management
1. Open **Employee Management**.
2. **Add Employee**:
   - Leave `Employee ID` blank (auto-generated as `EMP-XXXXX`).
   - Enter `First name`, `Last name`, `Salary`, and `Role detail` (e.g., cert expiry for Cook, team for Manager, workstation for Attendant, toolset for Mechanic).
   - Select `Role` (`Cook | Manager | Attendant | Mechanic`) and `Default shift` (`Morning` / `Afternoon`).
   - Click **Add Employee**.
3. **Modify Employee**:
   - Enter `Employee ID`, update any fields (leave `Salary` blank to keep the existing salary), and click **Modify Employee**.
4. **Set Shift / View Profile / Terminate**:
   - Enter `Employee ID` and click **Set Shift** to change default shift, **View Profile** to inspect full details and monthly pay, or **Terminate Employee** to soft-delete (retains historical data for accounting).

### B. Shift Scheduling
1. Open **Shift Scheduling**.
2. Enter `Employee ID`.
3. Set **Date** using `Today`, `-1d`, `+1d`, `+7d` (or type `YYYY-MM-DD`). Optionally enter **End date** for a multi-day range.
4. Choose `Morning` (06:00–14:00) or `Afternoon` (14:00–22:00), then click:
   - **Assign Shift** (enforces 1 shift per employee per day and blocks employees on approved leave).
   - **Swap Shift** (moves an existing assignment to the other shift).
   - **Remove Shift** (clears the assignment for that date).
5. Click **View Day** to see all scheduled employees for that date and any role-coverage warnings (e.g., no Cook scheduled).

### C. Leave & Attendance (Approval)
1. Open **Leave & Attendance**.
2. Review pending requests in the list on the right.
3. Enter the `Request ID` (e.g., `LV-001`) and click **Approve** or **Reject**.
   - Approving automatically marks the employee **Unavailable** on the shift roster for those dates and deducts from their annual leave balance.

### D. Reports
1. Open **Reports**.
2. View **Accounting Report** (individual salaries, total payroll, payroll by role, payroll by shift) or **Staffing Report** (active headcount, headcount by role, headcount by shift, role × shift matrix).
3. Export reports to CSV.

### E. Performance, Disciplinary & Audit
1. Open **Performance & Audit**.
2. **Disciplinary** tab: Enter `Employee ID`, `Date`, `Description`, select `Verbal` / `Written` / `Final`, and click **Log Incident**.
3. **Performance Review** tab: Enter `Employee ID`, `Cycle` (e.g., `2026-Annual`), `Score (0-100)`, `Comments`, and click **Submit Review**.
4. **Audit Log** tab: View recorded mutations (persisted to `data/audit.csv`).

---

## 6. Walkthrough for **Admin**

Admins have full access to every module listed in the **Manager** walkthrough above, plus full system administration across all accounts and data files in `data/` (`users.json`, `employees.csv`, `roster.csv`, `leave.csv`, `attendance.csv`, `audit.csv`, `settings.json`).
