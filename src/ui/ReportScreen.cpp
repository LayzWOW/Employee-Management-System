/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : ReportScreen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/ReportScreen.h"

#include "core/Util.h"
#include "ui/App.h"

using namespace ftxui;

void ReportScreen::onEnter() {
    clearMessage();
    lines_.clear();
    if (exportDir_.empty()) exportDir_ = app_.dataDir() + "/exports";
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
        std::string dir = Util::trim(exportDir_).empty() ? (app_.dataDir() + "/exports") : Util::trim(exportDir_);
        std::string prefix = Util::trim(exportPrefix_).empty() ? "report" : Util::sanitize(exportPrefix_);
        std::string names[] = {prefix + "_accounting.csv", prefix + "_staffing.csv"};
        std::string done;
        for (int i = 0; i < 2; ++i) {
            std::string path = dir + "/" + names[i];
            reports[i]->exportCSV(path);
            done += "Exported " + path + "\n";
        }
        const User* actor = app_.auth().getCurrentUser();
        app_.audit().log(actor ? actor->getUsername() : "system", "EXPORT_REPORTS", prefix, "", dir);
        app_.audit().save();
        setMessage(done, true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

Component ReportScreen::build() {
    InputOption noUnderlineOpt;
    noUnderlineOpt.transform = [](InputState state) {
        if (state.is_placeholder) state.element |= dim;
        return state.element;
    };
    auto dirIn = Input(&exportDir_, "export directory", noUnderlineOpt);
    auto prefixIn = Input(&exportPrefix_, "filename prefix", noUnderlineOpt);
    auto accBtn = Button("Accounting Report", [this] { show(std::make_unique<AccountingReport>(app_.employees())); }, btnOption(BtnVariant::Primary));
    auto staffBtn = Button("Staffing Report", [this] { show(std::make_unique<StaffingReport>(app_.employees())); }, btnOption(BtnVariant::Primary));
    auto exportBtn = Button("Export CSV", [this] { onExport(); }, btnOption());
    auto backBtn = Button("Back", [this] { app_.navigate(Page::Menu); }, btnOption());
    auto layout = Container::Vertical({dirIn, prefixIn, Container::Horizontal({accBtn, staffBtn, exportBtn, backBtn})});

    return Renderer(layout, [=] {
            Elements body;
            for (const auto& l : lines_) body.push_back(text(l));
            if (body.empty()) body.push_back(text("Pick a report below.") | dim);
            return vbox({text("Reports") | bold | hcenter,
                    separator(),
                    vbox(std::move(body)),
                    separator(),
                    field("Export dir:", dirIn),
                    field("File prefix:", prefixIn),
                    hbox({accBtn->Render(), text(" "), staffBtn->Render(), text(" "), exportBtn->Render(), text(" "),
                            backBtn->Render()}),
                    separator(),
                    messageElement()}) |
            border;
            });
}
