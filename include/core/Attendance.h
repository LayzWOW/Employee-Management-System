/*****************************************************************
 * Classes  : AttendanceRecord, AttendanceManager
 * Module   : Leave and Attendance
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : Clock in/out compares against the employee's shift
 *            (from the Roster, else the default shift).
 *            Late = more than 10 minutes after shift start
 *            (FR-ATT-002).  Overtime = hours beyond the standard
 *            shift length (FR-ATT-003).
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

#include "core/EmployeeManager.h"
#include "core/Roster.h"

class AttendanceRecord {
    public:
    AttendanceRecord(std::string recID, std::string clockIn);
    AttendanceRecord(std::string employeeId, std::string date,
                     std::string clockIn, std::string clockOut = "",
                     bool late = false, double overtimeHours = 0);

    const std::string &getEmployeeId() const { return employeeId_; }
    const std::string &getDate() const { return date_; }
    const std::string &getClockIn() const { return clockIn_; }
    const std::string &getClockOut() const { return clockOut_; }
    bool isLate() const { return late_; }
    double getOvertimeHours() const { return overtimeHours_; }
    bool isOpen() const { return clockOut_.empty(); }
    void close(const std::string &clockOut, double overtimeHours);
    void recordClockIn(const std::string &time);
    void recordClockOut(const std::string &time);
    std::string punctuality(const std::string &standardStart) const;
    double calculateOvertime(double standardHours) const;
    std::string toCSV() const;
    std::string describe() const;

    private:
    std::string employeeId_;
    std::string date_;
    std::string clockIn_;
    std::string clockOut_;
    bool late_;
    double overtimeHours_;
};

class AttendanceManager {
    public:
    static constexpr int LATE_GRACE_MINUTES = 10;

    AttendanceManager(const EmployeeManager &employees, const Roster &roster,
                      std::string filePath);

    void load();
    void save() const;

    AttendanceRecord &clockIn(const std::string &employeeId,
                              const std::string &date, const std::string &time);
    AttendanceRecord &clockOut(const std::string &employeeId,
                               const std::string &date,
                               const std::string &time);

    std::vector<const AttendanceRecord *>
    getRecordsFor(const std::string &employeeId) const;
    double getTotalOvertime(const std::string &employeeId) const;
    size_t count() const { return records_.size(); }

    private:
    AttendanceRecord *findRecord(const std::string &employeeId,
                                 const std::string &date);

    const EmployeeManager &employees_;
    const Roster &roster_;
    std::string filePath_;
    std::vector<AttendanceRecord> records_;
};
