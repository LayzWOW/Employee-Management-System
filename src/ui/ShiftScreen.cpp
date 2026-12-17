/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : ShiftScreen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/ShiftScreen.h"

#include <stdexcept>

#include "core/Util.h"
#include "ui/App.h"

using namespace ftxui;

void ShiftScreen::onEnter() {
    clearMessage();
}

void ShiftScreen::onAssign() {
    if (Util::trim(date_).empty()) date_ = Util::today();  // blank = today
    if (!requireManager()) return;
    try {
        ShiftType s = Types::parseShift(shiftNames_[static_cast<size_t>(shiftSel_)]);
        if (Util::trim(endDate_).empty()) {
            app_.roster().assignShift(id_, date_, s);
            setMessage("Assigned " + id_ + " to the " + Types::toString(s) + " shift on " + date_, true);
        } else {
            app_.roster().assignShift(id_, date_, endDate_, s);
            setMessage("Assigned " + id_ + " to the " + Types::toString(s) + " shift from " + date_ + " to " + endDate_, true);
        }
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void ShiftScreen::onSwap() {
    if (Util::trim(date_).empty()) date_ = Util::today();  // blank = today
    if (!requireManager()) return;
    try {
        ShiftType s = Types::parseShift(shiftNames_[static_cast<size_t>(shiftSel_)]);
        app_.roster().swapShift(id_, date_, s);
        setMessage("Swapped " + id_ + " to the " + Types::toString(s) + " shift on " + date_, true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void ShiftScreen::onRemove() {
    if (Util::trim(date_).empty()) date_ = Util::today();  // blank = today
    if (!requireManager()) return;
    try {
        app_.roster().removeAssignment(id_, date_);
        setMessage("Removed the shift of " + id_ + " on " + date_, true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void ShiftScreen::onViewDay() {
    if (Util::trim(date_).empty()) date_ = Util::today();  // blank = today
    if (!requireManager()) return;
    if (!Util::isValidDate(date_)) {
        setMessage("Invalid date (use YYYY-MM-DD)", false);
        return;
    }
    std::string out;
    for (const auto& l : app_.roster().describeDay(date_)) out += l + "\n";
    auto warnings = app_.roster().coverageWarnings(date_);
    for (const auto& w : warnings) out += w + "\n";
    setMessage(out, warnings.empty());
}

Component ShiftScreen::build() {
    InputOption noUnderlineOpt;
    noUnderlineOpt.transform = [](InputState state) {
        if (state.is_placeholder) state.element |= dim;
        return state.element;
    };
    auto idIn = Input(&id_, "EMP-10001", noUnderlineOpt);
    auto dateIn = Input(&date_, "YYYY-MM-DD (blank = today)", noUnderlineOpt);
    auto endIn = Input(&endDate_, "optional, for a date range", noUnderlineOpt);
    auto shiftToggle = Toggle(&shiftNames_, &shiftSel_);

    auto assignBtn = Button("Assign Shift", [this] { onAssign(); }, btnOption(BtnVariant::Primary));
    auto swapBtn = Button("Swap Shift", [this] { onSwap(); }, btnOption());
    auto removeBtn = Button("Remove Shift", [this] { onRemove(); }, btnOption(BtnVariant::Danger));
    auto viewBtn = Button("View Day", [this] { onViewDay(); }, btnOption());
    auto backBtn = Button("Back", [this] { app_.navigate(Page::Menu); }, btnOption());

    auto shiftDateBy = [](std::string& target, int delta) {
        std::string base = Util::isValidDate(target) ? target : Util::today();
        target = Util::daysToDate(Util::dateToDays(base) + delta);
    };
    auto dTodayBtn = Button("Today", [this] { date_ = Util::today(); }, btnOption(BtnVariant::Compact));
    auto dPrevBtn = Button("-1d", [this, shiftDateBy] { shiftDateBy(date_, -1); }, btnOption(BtnVariant::Compact));
    auto dNextBtn = Button("+1d", [this, shiftDateBy] { shiftDateBy(date_, 1); }, btnOption(BtnVariant::Compact));
    auto dWeekBtn = Button("+7d", [this, shiftDateBy] { shiftDateBy(date_, 7); }, btnOption(BtnVariant::Compact));
    auto dateRow = Container::Horizontal({dateIn, dTodayBtn, dPrevBtn, dNextBtn, dWeekBtn});

    auto layout = Container::Vertical({idIn, dateRow, endIn, shiftToggle,
            Container::Horizontal({assignBtn, swapBtn, removeBtn, viewBtn, backBtn})});

    return Renderer(layout, [=] {
            Elements ref;
            ref.push_back(text("Active employees") | bold);
            size_t shown = 0;
            for (const Employee* e : app_.employees().getActiveEmployees()) {
            if (shown++ >= 12) break;
            ref.push_back(text(e->getId() + " " + padRight(e->getFullName(), 14) + e->getRoleName()));
            }
            auto form = vbox({field("Employee ID:", idIn),
                    hbox({text("Date:") | size(WIDTH, EQUAL, 24), dateIn->Render() | flex,
                          text(" "), dTodayBtn->Render(), text(" "), dPrevBtn->Render(),
                          text(" "), dNextBtn->Render(), text(" "), dWeekBtn->Render()}),
                    field("End date (range):", endIn),
                    hbox({text("Shift:") | size(WIDTH, EQUAL, 24), shiftToggle->Render()}),
                    separator(),
                    hbox({assignBtn->Render(), text(" "), swapBtn->Render(), text(" "), removeBtn->Render(),
                          text(" "), viewBtn->Render(), text(" "), backBtn->Render()})});
            return vbox({text("Shift Scheduling") | bold | hcenter,
                    separator(),
                    hbox({form | flex, separator(), vbox(std::move(ref)) | size(WIDTH, EQUAL, 38)}),
                    separator(),
                    messageElement()}) |
            border;
    });
}
