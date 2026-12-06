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



App::App(const std::string& dataDir)
    : dataDir_(dataDir),
    auth_(dataDir + "/users.json"),
    employees_(dataDir + "/employees.csv"),
    roster_(employees_, dataDir + "/roster.csv"),
    leave_(employees_, dataDir + "/leave.csv"),
    attendance_(employees_, roster_, dataDir + "/attendance.csv"),
    settings_(dataDir + "/settings.json"),
    audit_(dataDir + "/audit.csv"),
    screen_(ftxui::ScreenInteractive::Fullscreen()) {
        if (Util::fileExists(dataDir + "/users.json")) auth_.load(); else auth_.seedDefaults();
        if (Util::fileExists(dataDir + "/employees.csv")) employees_.load(); else employees_.seedDefaults();
        screen_.TrackMouse(true);
        roster_.load();
        leave_.load();
        attendance_.load();
        settings_.load();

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
    for (auto& s : screens_) pages.push_back(s->build());
    auto root = ftxui::Container::Tab(pages, &page_);
    auto themed = ftxui::Renderer(root, [this, root] {
        const auto& pal = settings_.palette();
        auto doc = root->Render();
        if (pal.hasCustomBg) {
            doc = doc | ftxui::bgcolor(pal.bg) | ftxui::color(pal.fg);
        }
        return doc;
    });
    themed |= ftxui::CatchEvent([this](ftxui::Event e) {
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
