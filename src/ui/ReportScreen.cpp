#include "ui/ReportScreen.h"

#include "core/Util.h"
#include "ui/App.h"

using namespace ftxui;

void ReportScreen::onEnter() {
    clearMessage();
    lines_.clear();
}

void ReportScreen::show(std::unique_ptr<Report> report) {
    if (!requireManager()) return;
    clearMessage();
    lines_ = report->generate();  // virtual call: AccountingReport or StaffingReport
}

void ReportScreen::onExport() {
    if (!requireManager()) return;
    try {
        std::unique_ptr<Report> reports[] = {std::make_unique<AccountingReport>(app_.employees()),
            std::make_unique<StaffingReport>(app_.employees())};
        std::string names[] = {"accounting_report.csv", "staffing_report.csv"};
        std::string done;
        for (int i = 0; i < 2; ++i) {
            std::string path = app_.dataDir() + "/exports/" + names[i];
            reports[i]->exportCSV(path);
            done += "Exported " + path + "\n";
        }
        setMessage(done, true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

Component ReportScreen::build() {
    auto accBtn = Button("Accounting Report", [this] { show(std::make_unique<AccountingReport>(app_.employees())); }, ButtonOption::Ascii());
    auto staffBtn = Button("Staffing Report", [this] { show(std::make_unique<StaffingReport>(app_.employees())); }, ButtonOption::Ascii());
    auto exportBtn = Button("Export CSV", [this] { onExport(); }, ButtonOption::Ascii());
    auto backBtn = Button("Back", [this] { app_.navigate(Page::Menu); }, ButtonOption::Ascii());
    auto layout = Container::Horizontal({accBtn, staffBtn, exportBtn, backBtn});

    return Renderer(layout, [=] {
            Elements body;
            for (const auto& l : lines_) body.push_back(text(l));
            if (body.empty()) body.push_back(text("Pick a report below.") | dim);
            return vbox({text("Reports") | bold | hcenter,
                    separator(),
                    vbox(std::move(body)),
                    separator(),
                    hbox({accBtn->Render(), text(" "), staffBtn->Render(), text(" "), exportBtn->Render(), text(" "),
                            backBtn->Render()}),
                    separator(),
                    messageElement()}) |
            border;
            });
}
