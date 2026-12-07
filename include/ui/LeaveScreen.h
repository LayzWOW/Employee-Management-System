/*****************************************************************
 * Class    : LeaveScreen
 * Module   : Leave and Attendance (UI)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * Talks to LeaveManager and AttendanceManager.  Commands: Submit
 * Leave, Approve, Reject, Clock In, Clock Out, My Records.
 * Staff users always act on their own employee ID.
 *****************************************************************/
#pragma once
#include <vector>

#include "ui/Screen.h"

class LeaveScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Leave & Attendance"; }
  ftxui::Component build() override;
  void onEnter() override;

 private:
  std::string effectiveId() const;  // own ID for staff, typed ID for managers
  void onSubmit();
  void onApprove();
  void onReject();
  void onClockIn();
  void onClockOut();
  void onRecords();

  std::string id_, start_, end_, requestId_, clockDate_, clockTime_;
  std::vector<std::string> typeNames_{"Annual", "Sick", "Unpaid"};
  int typeSel_ = 0;
};
