/*****************************************************************
 * Classes  : AuditEntry, AuditLogger
 * Module   : Security & Audit Trails (FR-SEC-007, FR-SEC-008)
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

struct AuditEntry {
    std::string timestamp;
    std::string actorUserId;
    std::string action; // CREATE, UPDATE, DELETE
    std::string targetRecordId;
    std::string oldValue;
    std::string newValue;
};

class AuditLogger {
    public:
    explicit AuditLogger(std::string filePath = "");

    void log(const std::string &actorUserId, const std::string &action,
             const std::string &targetRecordId, const std::string &oldValue,
             const std::string &newValue);

    const std::vector<AuditEntry> &getEntries() const { return entries_; }
    void load();
    void save() const;

    private:
    std::string filePath_;
    std::vector<AuditEntry> entries_;
};
