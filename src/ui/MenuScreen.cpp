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
    opt.entries_option.transform = [this](const EntryState& state) {
        const auto& pal = app_.settings().palette();
        bool highlighted = state.focused || state.active;
        std::string numPrefix = std::to_string(state.index + 1) + ". ";
        auto prefix = text(highlighted ? "▸ " : "  ") | color(pal.accent);
        auto num = text(numPrefix) | (highlighted ? color(pal.accent) : dim);
        auto lbl = text(state.label);
        if (highlighted) {
            return hbox({prefix, num, lbl | bold | color(pal.accent)});
        }
        return hbox({prefix, num, lbl});
    };
    auto menu = Menu(&entries_, &selected_, opt);
    auto clickableMenu = CatchEvent(menu, [this, menu](Event e) {
        if (e.is_character() && e.character().size() == 1) {
            char c = e.character()[0];
            if (c >= '1' && c <= '9') {
                int idx = c - '1';
                if (idx >= 0 && idx < static_cast<int>(entries_.size())) {
                    selected_ = idx;
                    select();
                    return true;
                }
            }
        }
        if (e.is_mouse()) {
            if (e.mouse().motion == Mouse::Moved) {
                return menu->OnEvent(e);
            }
            if (e.mouse().button == Mouse::Left &&
                e.mouse().motion == Mouse::Pressed) {
                if (menu->OnEvent(e)) {
                    select();
                    return true;
                }
            }
        }
        return false;
    });
    return Renderer(clickableMenu, [=] {
            const auto& pal = app_.settings().palette();
            const User* u = app_.auth().getCurrentUser();
            std::string who = u ? u->getUsername() + " (" + Types::toString(u->getRole()) + ")" : "";
            return vbox({text("Main Menu") | bold | color(pal.accent) | hcenter,
                    text("Logged in as: " + who) | dim | hcenter,
                    separator(),
                    clickableMenu->Render(),
                    separator(),
                    text("1-" + std::to_string(entries_.size()) + ", Up/Down, or Click to open") | dim | hcenter}) |
            border | size(WIDTH, EQUAL, 54) | center;
            });
}
