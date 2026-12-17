/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : AuditLog.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/AuditLog.h"
#include "core/Util.h"

#include <ctime>

AuditLogger::AuditLogger(std::string filePath) : filePath_(std::move(filePath)) {}

void AuditLogger::log(const std::string& actorUserId, const std::string& action,
        const std::string& targetRecordId, const std::string& oldValue,
        const std::string& newValue) {
    std::time_t now = std::time(nullptr);
    char buf[32];
    std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", std::localtime(&now));
    entries_.push_back({buf, Util::sanitize(actorUserId), Util::sanitize(action),
                        Util::sanitize(targetRecordId), Util::sanitize(oldValue),
                        Util::sanitize(newValue)});
}

void AuditLogger::load() {
    if (filePath_.empty() || !Util::fileExists(filePath_)) return;
    entries_.clear();
    for (const auto& line : Util::readLines(filePath_)) {
        auto parts = Util::split(line, ',');
        if (parts.size() >= 6) {
            entries_.push_back({parts[0], parts[1], parts[2], parts[3], parts[4], parts[5]});
        }
    }
}

void AuditLogger::save() const {
    if (filePath_.empty()) return;
    std::vector<std::string> lines;
    lines.reserve(entries_.size());
    for (const auto& e : entries_) {
        lines.push_back(e.timestamp + "," + e.actorUserId + "," + e.action + "," +
                        e.targetRecordId + "," + e.oldValue + "," + e.newValue);
    }
    Util::writeLines(filePath_, lines);
}
