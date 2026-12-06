/*****************************************************************
 * Class    : PerformanceScreen
 * Module   : Disciplinary, Performance & Audit UI
 *****************************************************************/
#pragma once
#include <string>
#include <vector>

#include "ui/Screen.h"

class PerformanceScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Performance & Audit"; }
  ftxui::Component build() override;
  void onEnter() override;

 private:
  void doLogIncident();
  void doSubmitReview();

  int tab_ = 0;
  std::vector<std::string> tabNames_ = {"Disciplinary", "Performance Review", "Audit Log"};

  // Disciplinary fields
  std::string incEmpId_;
  std::string incDate_;
  std::string incDesc_;
  int incLevel_ = 0;
  std::vector<std::string> levelNames_ = {"Verbal", "Written", "Final"};

  // Review fields
  std::string revEmpId_;
  std::string revCycle_ = "2026-Annual";
  std::string revScore_ = "85";
  std::string revComments_;
};
