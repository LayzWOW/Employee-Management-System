/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : MenuScreen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/MenuScreen.h"

#include "ui/App.h"

using namespace ftxui;

void MenuScreen::onEnter() {
    clearMessage();
    selected_ = 0;
    entries_.clear();
    if (app_.auth().canManage()) {
        entries_ = {"Employee Management", "Shift Scheduling", "Reports", "Leave & Attendance",
                    "Performance & Audit"};
    } else {
        entries_ = {"Leave & Attendance", "Performance & Audit"};
    }
    entries_.push_back("Settings");
    entries_.push_back("Logout");
}

void MenuScreen::select() {
    if (selected_ < 0 || selected_ >= static_cast<int>(entries_.size())) return;
    const std::string& e = entries_[static_cast<size_t>(selected_)];
    if (e == "Employee Management") app_.navigate(Page::Employees);
    else if (e == "Shift Scheduling") app_.navigate(Page::Shifts);
    else if (e == "Reports") app_.navigate(Page::Reports);
    else if (e == "Leave & Attendance") app_.navigate(Page::Leave);
    else if (e == "Performance & Audit") app_.navigate(Page::Performance);
    else if (e == "Settings") app_.navigate(Page::Settings);
    else if (e == "Logout") app_.logout();
}

Component MenuScreen::build() {
    MenuOption opt;
    opt.on_enter = [this] { select(); };
    opt.entries_option.transform = [](const EntryState& state) {
        auto prefix = text(state.focused ? "> " : "  ") | color(Color::Cyan);
        auto lbl = text(state.label);
        if (state.focused) return hbox({prefix, lbl | bold | color(Color::Cyan)});
        return hbox({prefix, lbl});
    };
    auto menu = Menu(&entries_, &selected_, opt);
    auto clickableMenu = CatchEvent(menu, [this, menu](Event e) {
        if (e.is_mouse() && e.mouse().button == Mouse::Left &&
            e.mouse().motion == Mouse::Pressed) {
            if (menu->OnEvent(e)) {
                select();
                return true;
            }
        }
        return false;
    });
    return Renderer(clickableMenu, [=] {
            const User* u = app_.auth().getCurrentUser();
            std::string who = u ? u->getUsername() + " (" + Types::toString(u->getRole()) + ")" : "";
            return vbox({text("Main Menu") | bold | hcenter,
                    text("Logged in as: " + who) | dim | hcenter,
                    separator(),
                    clickableMenu->Render(),
                    separator(),
                    text("Up/Down or Click to open") | dim}) |
            border | size(WIDTH, EQUAL, 50) | center;
            });
}
