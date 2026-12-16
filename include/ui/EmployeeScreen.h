/*****************************************************************
 * Class    : EmployeeScreen
 * Module   : Employee Management (UI)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * Talks only to EmployeeManager.  Commands: Add Employee,
 * Modify Employee, Set Shift, Terminate Employee, View Profile.
 *****************************************************************/
#pragma once
#include <vector>

#include "ui/Screen.h"

class EmployeeScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Employee Management"; }
  ftxui::Component build() override;

 private:
  void onAdd();
  void onModify();
  void onSetShift();
  void onTerminate();
  void onView();
  void clearForm();

  std::string id_, first_, last_, salary_, detail_, searchQuery_;
  std::vector<std::string> roleNames_{"Cook", "Manager", "Attendant", "Mechanic"};
  std::vector<std::string> shiftNames_{"Morning", "Afternoon"};
  int roleSel_ = 0;
  int shiftSel_ = 0;
  int pageIndex_ = 0;
  bool confirmTerminate_ = false;
  bool showProfile_ = false;
  std::string profileText_;
  int profileScroll_ = 0;
};
