/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : LeaveScreen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/LeaveScreen.h"

#include <stdexcept>

#include "core/Util.h"
#include "ui/App.h"

using namespace ftxui;

void LeaveScreen::onEnter() {
    clearMessage();
    const User* u = app_.auth().getCurrentUser();
    if (u && !app_.auth().canManage()) id_ = u->getEmployeeId();
}

std::string LeaveScreen::effectiveId() const {
    const User* u = app_.auth().getCurrentUser();
    if (u && !app_.auth().canManage()) return u->getEmployeeId();
    return id_;
}

void LeaveScreen::onSubmit() {
    try {
        auto& r = app_.leave().submitRequest(effectiveId(), Types::parseLeaveType(typeNames_[static_cast<size_t>(typeSel_)]), start_, end_);
        setMessage("Leave request " + r.getId() + " submitted (Pending).", true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void LeaveScreen::onApprove() {
    if (!requireManager()) return;
    try {
        app_.leave().approveRequest(requestId_, app_.roster());
        setMessage(requestId_ + " approved. The employee is now unavailable on those dates.", true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void LeaveScreen::onReject() {
    if (!requireManager()) return;
    try {
        app_.leave().rejectRequest(requestId_);
        setMessage(requestId_ + " rejected.", true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void LeaveScreen::onClockIn() {
    if (Util::trim(clockDate_).empty()) clockDate_ = Util::today();  // blank = today
    try {
        std::string t = Util::trim(clockTime_).empty() ? Util::nowTime() : clockTime_;
        auto& r = app_.attendance().clockIn(effectiveId(), clockDate_, t);
        setMessage("Clocked in at " + r.getClockIn() + (r.isLate() ? " (LATE)" : " (on time)"), !r.isLate());
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void LeaveScreen::onClockOut() {
    if (Util::trim(clockDate_).empty()) clockDate_ = Util::today();  // blank = today
    try {
        std::string t = Util::trim(clockTime_).empty() ? Util::nowTime() : clockTime_;
        auto& r = app_.attendance().clockOut(effectiveId(), clockDate_, t);
        setMessage("Clocked out at " + r.getClockOut() + ", overtime " + Util::money(r.getOvertimeHours()) + "h", true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void LeaveScreen::onRecords() {
    std::string eid = effectiveId();
    if (!app_.employees().findEmployee(eid)) {
        setMessage("Employee " + eid + " not found", false);
        return;
    }
    std::string out = "Records for " + eid + "  (annual leave balance: " +
        std::to_string(app_.leave().getAnnualBalance(eid)) + " days)\n";
    auto recs = app_.attendance().getRecordsFor(eid);
    size_t from = recs.size() > 5 ? recs.size() - 5 : 0;
    for (size_t i = from; i < recs.size(); ++i) out += recs[i]->describe() + "\n";
    if (recs.empty()) out += "(no attendance yet)\n";
    out += "Total overtime: " + Util::money(app_.attendance().getTotalOvertime(eid)) + "h";
    setMessage(out, true);
}

Component LeaveScreen::build() {
    InputOption noUnderlineOpt;
    noUnderlineOpt.transform = [](InputState state) {
        if (state.is_placeholder) state.element |= dim;
        if (state.focused) state.element |= bold;
        return state.element;
    };

    auto toggleOpt = MenuOption::Toggle();
    toggleOpt.entries_option.transform = [](const EntryState& state) {
        Element e = text(state.label);
        if (state.active) e = e | bold | inverted;
        else if (state.focused) e = e | bold;
        return e;
    };

    auto idIn = Input(&id_, "EMP-10001 (managers only)", noUnderlineOpt);
    auto startIn = Input(&start_, "YYYY-MM-DD", noUnderlineOpt);
    auto endIn = Input(&end_, "YYYY-MM-DD", noUnderlineOpt);
    auto reqIn = Input(&requestId_, "LV-001", noUnderlineOpt);
    auto dateIn = Input(&clockDate_, "YYYY-MM-DD (blank = today)", noUnderlineOpt);
    auto timeIn = Input(&clockTime_, "HH:MM (blank = now)", noUnderlineOpt);
    auto typeToggle = Menu(&typeNames_, &typeSel_, toggleOpt);

    auto submitBtn = Button("Submit Leave", [this] { onSubmit(); }, btnOption(BtnVariant::Primary));
    auto approveBtn = Button("Approve", [this] { onApprove(); }, btnOption(BtnVariant::Primary));
    auto rejectBtn = Button("Reject", [this] { onReject(); }, btnOption(BtnVariant::Danger));
    auto inBtn = Button("Clock In", [this] { onClockIn(); }, btnOption());
    auto outBtn = Button("Clock Out", [this] { onClockOut(); }, btnOption());
    auto recBtn = Button("My Records", [this] { onRecords(); }, btnOption());
    auto backBtn = Button("Back", [this] { app_.navigate(Page::Menu); }, btnOption());

    auto shiftDateBy = [](std::string& target, int delta) {
        std::string base = Util::isValidDate(target) ? target : Util::today();
        target = Util::daysToDate(Util::dateToDays(base) + delta);
    };
    auto sTodayBtn = Button("Today", [this] { start_ = Util::today(); }, ButtonOption::Ascii());
    auto sPrevBtn = Button("-1d", [this, shiftDateBy] { shiftDateBy(start_, -1); }, ButtonOption::Ascii());
    auto sNextBtn = Button("+1d", [this, shiftDateBy] { shiftDateBy(start_, 1); }, ButtonOption::Ascii());
    auto startRow = Container::Horizontal({startIn, sTodayBtn, sPrevBtn, sNextBtn});

    auto eTodayBtn = Button("Today", [this] { end_ = Util::today(); }, ButtonOption::Ascii());
    auto ePrevBtn = Button("-1d", [this, shiftDateBy] { shiftDateBy(end_, -1); }, ButtonOption::Ascii());
    auto eNextBtn = Button("+1d", [this, shiftDateBy] { shiftDateBy(end_, 1); }, ButtonOption::Ascii());
    auto endRow = Container::Horizontal({endIn, eTodayBtn, ePrevBtn, eNextBtn});

    auto layout = Container::Vertical({idIn, typeToggle, startRow, endRow, reqIn, dateIn, timeIn,
            Container::Horizontal({submitBtn, approveBtn, rejectBtn}),
            Container::Horizontal({inBtn, outBtn, recBtn, backBtn})});

    return Renderer(layout, [=] {
            Elements list;
            list.push_back(text("Leave requests") | bold);
            std::vector<const LeaveRequest*> reqs = app_.auth().canManage() ? app_.leave().getAllRequests()
            : app_.leave().getRequestsFor(effectiveId());
            size_t from = reqs.size() > 10 ? reqs.size() - 10 : 0;
            for (size_t i = from; i < reqs.size(); ++i) list.push_back(text(reqs[i]->describe()));
            if (reqs.empty()) list.push_back(text("(none)") | dim);

            auto form = vbox({field("Employee ID:", idIn),
                    hbox({text("Leave type:") | size(WIDTH, EQUAL, 24), typeToggle->Render()}),
                    hbox({text("Start date:") | size(WIDTH, EQUAL, 24), startIn->Render() | flex,
                          text(" "), sTodayBtn->Render(), text(" "), sPrevBtn->Render(),
                          text(" "), sNextBtn->Render()}),
                    hbox({text("End date:") | size(WIDTH, EQUAL, 24), endIn->Render() | flex,
                          text(" "), eTodayBtn->Render(), text(" "), ePrevBtn->Render(),
                          text(" "), eNextBtn->Render()}),
                    field("Request ID (approve):", reqIn),
                    field("Clock date:", dateIn),
                    field("Clock time:", timeIn),
                    separator(),
                    hbox({submitBtn->Render(), text(" "), approveBtn->Render(), text(" "), rejectBtn->Render()}),
                    hbox({inBtn->Render(), text(" "), outBtn->Render(), text(" "), recBtn->Render(), text(" "),
                            backBtn->Render()})});
            return vbox({text("Leave & Attendance") | bold | hcenter,
                    separator(),
                    hbox({form | flex, separator(), vbox(std::move(list)) | size(WIDTH, EQUAL, 52)}),
                    separator(),
                    messageElement()}) |
                border;
    });
}
