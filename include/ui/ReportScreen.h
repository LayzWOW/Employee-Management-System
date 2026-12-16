/*****************************************************************
 * Class    : ReportScreen
 * Module   : Reporting (UI)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * Talks only to Report subclasses.  Commands: Accounting Report,
 * Staffing Report, Export CSV.
 *****************************************************************/
#pragma once
#include <memory>

#include "core/Report.h"
#include "ui/Screen.h"

class ReportScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Reports"; }
  ftxui::Component build() override;
  void onEnter() override;

 private:
  void show(std::unique_ptr<Report> report);
  void onExport();

  std::vector<std::string> lines_;
  std::string exportDir_;
  std::string exportPrefix_ = "report";
};
