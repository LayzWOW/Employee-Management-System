/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Performance.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Performance.h"

#include <stdexcept>

DisciplinaryIncident& PerformanceManager::logIncident(const std::string& employeeId,
        const std::string& date,
        const std::string& description,
        WarningLevel level) {
    if (employeeId.empty()) throw std::invalid_argument("Employee ID cannot be empty.");
    if (description.empty()) throw std::invalid_argument("Description cannot be empty.");
    std::string id = "INC-" + std::to_string(incidents_.size() + 1);
    incidents_.push_back({id, employeeId, date, description, level, false, ""});
    return incidents_.back();
}

void PerformanceManager::acknowledgeIncident(const std::string& incidentId,
        const std::string& signedAckPath) {
    for (auto& inc : incidents_) {
        if (inc.incidentId == incidentId) {
            inc.acknowledged = true;
            inc.signedAckPath = signedAckPath;
            return;
        }
    }
    throw std::invalid_argument("Incident not found: " + incidentId);
}

std::vector<const DisciplinaryIncident*> PerformanceManager::getIncidentsFor(
        const std::string& employeeId) const {
    std::vector<const DisciplinaryIncident*> out;
    for (const auto& inc : incidents_) {
        if (inc.employeeId == employeeId) out.push_back(&inc);
    }
    return out;
}

PerformanceReview& PerformanceManager::submitReview(const std::string& employeeId,
        const std::string& cycle,
        const std::string& reviewerId, double score,
        const std::string& comments) {
    if (employeeId.empty()) throw std::invalid_argument("Employee ID cannot be empty.");
    if (score < 0.0 || score > 100.0) {
        throw std::invalid_argument("Performance score must be between 0 and 100.");
    }
    std::string id = "REV-" + std::to_string(reviews_.size() + 1);
    reviews_.push_back({id, employeeId, cycle, reviewerId, score, comments});
    return reviews_.back();
}

std::vector<const PerformanceReview*> PerformanceManager::getReviewsFor(
        const std::string& employeeId) const {
    std::vector<const PerformanceReview*> out;
    for (const auto& rev : reviews_) {
        if (rev.employeeId == employeeId) out.push_back(&rev);
    }
    return out;
}
