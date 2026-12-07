/*****************************************************************
 * Class    : ShiftScreen
 * Module   : Shift Scheduling (UI)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * Talks only to Roster.  Commands: Assign Shift, Swap Shift,
 * Remove Shift, View Day, plus coverage warnings.
 *****************************************************************/
#pragma once
#include <vector>

#include "ui/Screen.h"

class ShiftScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Shift Scheduling"; }
  ftxui::Component build() override;
  void onEnter() override;

 private:
  void onAssign();
  void onSwap();
  void onRemove();
  void onViewDay();

  std::string id_, date_, endDate_;
  std::vector<std::string> shiftNames_{"Morning", "Afternoon"};
  int shiftSel_ = 0;
};
