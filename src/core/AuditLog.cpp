#include "core/AuditLog.h"

#include <ctime>
#include <fstream>

AuditLogger::AuditLogger(std::string filePath) : filePath_(std::move(filePath)) {}

void AuditLogger::log(const std::string& actorUserId, const std::string& action,
        const std::string& targetRecordId, const std::string& oldValue,
        const std::string& newValue) {
    std::time_t now = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", std::localtime(&now));
    entries_.push_back({buf, actorUserId, action, targetRecordId, oldValue, newValue});
}

void AuditLogger::save() const {
    if (filePath_.empty()) return;
    std::ofstream out(filePath_);
    for (const auto& e : entries_) {
        out << e.timestamp << "," << e.actorUserId << "," << e.action << "," << e.targetRecordId
            << "," << e.oldValue << "," << e.newValue << "\n";
    }
}
