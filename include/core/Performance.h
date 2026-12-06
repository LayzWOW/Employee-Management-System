/*****************************************************************
 * Classes  : DisciplinaryIncident, PerformanceReview, PerformanceManager
 * Module   : Disciplinary and Performance Tracking (FR-DIS-001/002, FR-PER-001/002)
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

enum class WarningLevel { Verbal, Written, Final };

struct DisciplinaryIncident {
  std::string incidentId;
  std::string employeeId;
  std::string date;
  std::string description;
  WarningLevel level = WarningLevel::Verbal;
  bool acknowledged = false;
  std::string signedAckPath;
};

struct PerformanceReview {
  std::string reviewId;
  std::string employeeId;
  std::string cycle;       // e.g. "2026-Annual", "2026-H1"
  std::string reviewerId;
  double score = 0.0;      // 0.0 - 100.0
  std::string comments;
};

class PerformanceManager {
 public:
  DisciplinaryIncident& logIncident(const std::string& employeeId, const std::string& date,
                                    const std::string& description, WarningLevel level);
  void acknowledgeIncident(const std::string& incidentId, const std::string& signedAckPath);
  std::vector<const DisciplinaryIncident*> getIncidentsFor(const std::string& employeeId) const;

  PerformanceReview& submitReview(const std::string& employeeId, const std::string& cycle,
                                  const std::string& reviewerId, double score,
                                  const std::string& comments);
  std::vector<const PerformanceReview*> getReviewsFor(const std::string& employeeId) const;

 private:
  std::vector<DisciplinaryIncident> incidents_;
  std::vector<PerformanceReview> reviews_;
};
