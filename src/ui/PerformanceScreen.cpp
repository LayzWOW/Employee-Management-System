/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : PerformanceScreen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/PerformanceScreen.h"

#include "core/Util.h"
#include "ui/App.h"

using namespace ftxui;

void PerformanceScreen::onEnter() {
  clearMessage();
  incDate_ = Util::today();
}

void PerformanceScreen::doLogIncident() {
  if (!requireManager()) return;
  try {
    WarningLevel lvl = static_cast<WarningLevel>(incLevel_);
    auto& inc = app_.performance().logIncident(incEmpId_, incDate_, incDesc_, lvl);
    const User* u = app_.auth().getCurrentUser();
    app_.audit().log(u ? u->getUsername() : "system", "CREATE", inc.incidentId, "", incDesc_);
    app_.audit().save();
    setMessage("Logged incident " + inc.incidentId, true);
    incDesc_.clear();
  } catch (const std::exception& ex) {
    setMessage(std::string("Error: ") + ex.what(), false);
  }
}

void PerformanceScreen::doSubmitReview() {
  if (!requireManager()) return;
  try {
    double score = 0.0;
    if (!Util::parseDouble(revScore_, score)) throw std::invalid_argument("Invalid score");
    const User* u = app_.auth().getCurrentUser();
    std::string reviewer = u ? u->getUsername() : "manager";
    auto& rev = app_.performance().submitReview(revEmpId_, revCycle_, reviewer, score, revComments_);
    app_.audit().log(reviewer, "CREATE", rev.reviewId, "", revScore_);
    app_.audit().save();
    setMessage("Submitted review " + rev.reviewId, true);
    revComments_.clear();
  } catch (const std::exception& ex) {
    setMessage(std::string("Error: ") + ex.what(), false);
  }
}

Component PerformanceScreen::build() {
  auto tabs = Toggle(&tabNames_, &tab_);

  InputOption noUnderlineOpt;
  noUnderlineOpt.transform = [](InputState state) {
    if (state.is_placeholder) state.element |= dim;
    return state.element;
  };
  auto incEmpIn = Input(&incEmpId_, "EMP-10001", noUnderlineOpt);
  auto incDateIn = Input(&incDate_, "YYYY-MM-DD", noUnderlineOpt);
  auto incDescIn = Input(&incDesc_, "Description", noUnderlineOpt);
  auto incLvlRadio = Radiobox(&levelNames_, &incLevel_);
  auto incBtn = Button("Log Incident", [this] { doLogIncident(); }, btnOption(BtnVariant::Primary));
  auto incForm = Container::Vertical({incEmpIn, incDateIn, incDescIn, incLvlRadio, incBtn});

  auto revEmpIn = Input(&revEmpId_, "EMP-10001", noUnderlineOpt);
  auto revCycleIn = Input(&revCycle_, "2026-Annual", noUnderlineOpt);
  auto revScoreIn = Input(&revScore_, "0-100", noUnderlineOpt);
  auto revCommIn = Input(&revComments_, "Comments", noUnderlineOpt);
  auto revBtn = Button("Submit Review", [this] { doSubmitReview(); }, btnOption(BtnVariant::Primary));
  auto revForm = Container::Vertical({revEmpIn, revCycleIn, revScoreIn, revCommIn, revBtn});

  auto auditView = Renderer([] { return text("Recent Audit Entries:"); });

  auto tabBody = Container::Tab({incForm, revForm, auditView}, &tab_);
  auto backBtn = Button("Back (Esc)", [this] { app_.navigate(Page::Menu); }, btnOption());
  auto root = Container::Vertical({tabs, tabBody, backBtn});

  return Renderer(root, [=] {
    Elements body;
    if (tab_ == 0) {
      body = {
          hbox({text("Employee ID : "), incEmpIn->Render()}),
          hbox({text("Date        : "), incDateIn->Render()}),
          hbox({text("Description : "), incDescIn->Render()}),
          hbox({text("Level       : "), incLvlRadio->Render()}),
          incBtn->Render(),
      };
    } else if (tab_ == 1) {
      body = {
          hbox({text("Employee ID : "), revEmpIn->Render()}),
          hbox({text("Cycle       : "), revCycleIn->Render()}),
          hbox({text("Score (0-100): "), revScoreIn->Render()}),
          hbox({text("Comments    : "), revCommIn->Render()}),
          revBtn->Render(),
      };
    } else {
      const auto& entries = app_.audit().getEntries();
      if (entries.empty()) {
        body.push_back(text("No audit entries recorded yet.") | dim);
      } else {
        for (const auto& e : entries) {
          body.push_back(text(e.timestamp + " | " + e.actorUserId + " | " + e.action + " | " +
                              e.targetRecordId + " | " + e.oldValue + " -> " + e.newValue));
        }
      }
    }

    return vbox({
               text("Performance, Disciplinary & Audit") | bold | hcenter,
               separator(),
               tabs->Render() | hcenter,
               separator(),
               vbox(std::move(body)) | flex,
               separator(),
               messageElement(),
               backBtn->Render(),
           }) |
           border | size(WIDTH, GREATER_THAN, 64) | center;
  });
}
