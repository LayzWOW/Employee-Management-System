/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : App.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/App.h"

#include "core/Util.h"
#include "ui/EmployeeScreen.h"
#include "ui/LeaveScreen.h"
#include "ui/LoginScreen.h"
#include "ui/MenuScreen.h"
#include "ui/PerformanceScreen.h"
#include "ui/ReportScreen.h"
#include "ui/SettingsScreen.h"
#include "ui/ShiftScreen.h"

App::App(const std::string &dataDir)
    : dataDir_(dataDir), auth_(dataDir + "/users.json"),
      employees_(dataDir + "/employees.csv"),
      roster_(employees_, dataDir + "/roster.csv"),
      leave_(employees_, dataDir + "/leave.csv"),
      attendance_(employees_, roster_, dataDir + "/attendance.csv"),
      settings_(dataDir + "/settings.json"), audit_(dataDir + "/audit.csv"),
      screen_(ftxui::ScreenInteractive::Fullscreen()) {
    if (Util::fileExists(dataDir + "/users.json"))
        auth_.load();
    else
        auth_.seedDefaults();
    if (Util::fileExists(dataDir + "/employees.csv"))
        employees_.load();
    else
        employees_.seedDefaults();
    screen_.TrackMouse(true);
    roster_.load();
    leave_.load();
    attendance_.load();
    settings_.load();
    audit_.load();

    // Order must match enum class Page
    screens_.push_back(std::make_unique<LoginScreen>(*this));
    screens_.push_back(std::make_unique<MenuScreen>(*this));
    screens_.push_back(std::make_unique<EmployeeScreen>(*this));
    screens_.push_back(std::make_unique<ShiftScreen>(*this));
    screens_.push_back(std::make_unique<ReportScreen>(*this));
    screens_.push_back(std::make_unique<LeaveScreen>(*this));
    screens_.push_back(std::make_unique<PerformanceScreen>(*this));
    screens_.push_back(std::make_unique<SettingsScreen>(*this));
}

App::~App() = default;

int App::run() {
    ftxui::Components pages;
    for (auto &s : screens_)
        pages.push_back(s->build());
    auto root = ftxui::Container::Tab(pages, &page_);
    auto themed = ftxui::Renderer(root, [this, root] {
        const auto &pal = settings_.palette();
        const User *u = auth_.getCurrentUser();
        std::string screenName =
            (page_ >= 0 && static_cast<size_t>(page_) < screens_.size())
                ? screens_[static_cast<size_t>(page_)]->getName()
                : "";
        std::string userInfo =
            u ? u->getUsername() + " [" + Types::toString(u->getRole()) + "]" : "Guest";

        auto header = ftxui::hbox({
            ftxui::text(" EMS ") | ftxui::bold | ftxui::color(pal.accent),
            ftxui::text("› " + screenName) | ftxui::dim,
            ftxui::filler(),
            ftxui::text(userInfo + " ") | ftxui::color(pal.accent),
            ftxui::text("| " + Util::today() + " ") | ftxui::dim,
        });

        auto footer = ftxui::hbox({
            ftxui::text(" Esc: Menu ") | ftxui::dim,
            ftxui::text("|") | ftxui::dim,
            ftxui::text(" Tab: Next Field ") | ftxui::dim,
            ftxui::text("|") | ftxui::dim,
            ftxui::text(" Enter: Activate ") | ftxui::dim,
            ftxui::text("|") | ftxui::dim,
            ftxui::text(" ?: Help ") | ftxui::dim,
            ftxui::filler(),
            ftxui::text(" Hover/Click Enabled ") | ftxui::dim,
        });
        auto doc = ftxui::vbox({
            header,
            ftxui::separator(),
            root->Render() | ftxui::flex,
            ftxui::separator(),
            footer,
        });
        if (showHelp_) {
            auto modalBg = pal.hasCustomBg ? pal.bg : ftxui::Color::Black;
            auto modalFg = pal.hasCustomBg ? pal.fg : ftxui::Color::White;
            auto helpBox = ftxui::vbox({
                ftxui::text("Keyboard Shortcuts & Help") | ftxui::bold | ftxui::color(pal.accent) | ftxui::center,
                ftxui::separator(),
                ftxui::text("  Esc        : Return to Main Menu (or close modal)"),
                ftxui::text("  Tab / S-Tab: Move between inputs & buttons"),
                ftxui::text("  Arrow Keys : Navigate lists & menus"),
                ftxui::text("  1-9 (Menu) : Jump directly to a menu item"),
                ftxui::text("  Mouse      : Hover highlights & click to activate"),
                ftxui::text("  Enter      : Activate focused button / submit"),
                ftxui::text("  ? or F1    : Toggle this help overlay"),
                ftxui::separator(),
                ftxui::text("Press Esc, ?, or F1 to close") | ftxui::dim | ftxui::center,
            }) | ftxui::border | ftxui::bgcolor(modalBg) | ftxui::color(modalFg);
            doc = ftxui::dbox({doc, ftxui::center(helpBox)});
        }
        if (pal.hasCustomBg) {
            doc = doc | ftxui::bgcolor(pal.bg) | ftxui::color(pal.fg);
        }
        return doc;
    });
    themed |= ftxui::CatchEvent([this](ftxui::Event e) {
        if (e == ftxui::Event::F1 || e == ftxui::Event::Character('?')) {
            showHelp_ = !showHelp_;
            return true;
        }
        if (showHelp_) {
            if (e == ftxui::Event::Escape) {
                showHelp_ = false;
                return true;
            }
            return true;
        }
        if (e == ftxui::Event::Escape && page_ > static_cast<int>(Page::Menu)) {
            navigate(Page::Menu);
            return true;
        }
        return false;
    });
    navigate(Page::Login);
    screen_.Loop(themed);
    return 0;
}

void App::navigate(Page page) {
    page_ = static_cast<int>(page);
    screens_[static_cast<size_t>(page_)]->onEnter();
}

void App::logout() {
    auth_.logout();
    navigate(Page::Login);
}

void App::quit() { screen_.Exit(); }
