#include "ui/EmployeeScreen.h"

#include <stdexcept>

#include "core/Util.h"
#include "ui/App.h"

using namespace ftxui;

void EmployeeScreen::clearForm() {
    first_.clear();
    last_.clear();
    salary_.clear();
    detail_.clear();
}

void EmployeeScreen::onAdd() {
    if (!requireManager()) return;
    try {
        double salary = 0;
        if (!Util::parseDouble(salary_, salary)) throw std::invalid_argument("Salary must be a number");
        Employee& e = app_.employees().addEmployee(first_, last_, salary,
                Types::parseEmployeeRole(roleNames_[static_cast<size_t>(roleSel_)]),
                Types::parseShift(shiftNames_[static_cast<size_t>(shiftSel_)]), detail_);
        setMessage("Employee added: " + e.getId() + " " + e.getFullName(), true);
        clearForm();
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void EmployeeScreen::onModify() {
    if (!requireManager()) return;
    try {
        double salary = -1;
        if (!Util::trim(salary_).empty() && !Util::parseDouble(salary_, salary))
            throw std::invalid_argument("Salary must be a number");
        app_.employees().modifyEmployee(id_, first_, last_, salary, detail_);
        setMessage("Employee " + id_ + " updated (empty fields were kept).", true);
        clearForm();
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void EmployeeScreen::onSetShift() {
    if (!requireManager()) return;
    try {
        ShiftType s = Types::parseShift(shiftNames_[static_cast<size_t>(shiftSel_)]);
        app_.employees().changeDefaultShift(id_, s);
        setMessage("Default shift of " + id_ + " is now " + Types::toString(s), true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void EmployeeScreen::onTerminate() {
    if (!requireManager()) return;
    try {
        app_.employees().terminateEmployee(id_);
        setMessage("Employee " + id_ + " terminated (record kept for accounting history).", true);
    } catch (const std::exception& ex) {
        setMessage(ex.what(), false);
    }
}

void EmployeeScreen::onView() {
    const Employee* e = app_.employees().findEmployee(id_);
    if (!e) setMessage("Employee " + id_ + " not found", false);
    else setMessage(e->displayProfile(), true);
}

Component EmployeeScreen::build() {
    InputOption noUnderlineOpt;
    noUnderlineOpt.transform = [](InputState state) {
        if (state.is_placeholder) state.element |= dim;
        return state.element;
    };
    auto idIn = Input(&id_, "EMP-10001", noUnderlineOpt);
    auto firstIn = Input(&first_, "first name", noUnderlineOpt);
    auto lastIn = Input(&last_, "last name", noUnderlineOpt);
    auto salaryIn = Input(&salary_, "e.g. 2500", noUnderlineOpt);
    auto detailIn = Input(&detail_, "cert expiry / team / workstation / toolset", noUnderlineOpt);
    auto roleToggle = Toggle(&roleNames_, &roleSel_);
    auto shiftToggle = Toggle(&shiftNames_, &shiftSel_);

    auto addBtn = Button("Add Employee", [this] { onAdd(); }, ButtonOption::Ascii());
    auto modBtn = Button("Modify Employee", [this] { onModify(); }, ButtonOption::Ascii());
    auto shiftBtn = Button("Set Shift", [this] { onSetShift(); }, ButtonOption::Ascii());
    auto termBtn = Button("Terminate Employee", [this] { onTerminate(); }, ButtonOption::Ascii());
    auto viewBtn = Button("View Profile", [this] { onView(); }, ButtonOption::Ascii());
    auto backBtn = Button("Back", [this] { app_.navigate(Page::Menu); }, ButtonOption::Ascii());

    auto layout = Container::Vertical({idIn, firstIn, lastIn, salaryIn, detailIn, roleToggle, shiftToggle,
            Container::Horizontal({addBtn, modBtn, shiftBtn}),
            Container::Horizontal({termBtn, viewBtn, backBtn})});

    return Renderer(layout, [=] {
            Elements rows;
            rows.push_back(text(padRight("ID", 11) + padRight("Name", 18) + padRight("Role", 11) +
                        padRight("Shift", 11) + padRight("Salary", 10) + "Status") | bold);
            auto all = app_.employees().getAllEmployees();
            size_t shown = 0;
            for (const Employee* e : all) {
            if (shown++ >= 9) break;
            auto row = text(padRight(e->getId(), 11) + padRight(e->getFullName(), 18) + padRight(e->getRoleName(), 11) +
                    padRight(Types::toString(e->getDefaultShift()), 11) + padRight(Util::money(e->getSalary()), 10) +
                    Types::toString(e->getStatus()));
            rows.push_back(e->isActive() ? row : row | dim);
            }
            if (all.size() > 9) rows.push_back(text("... and " + std::to_string(all.size() - 9) + " more") | dim);

            return vbox({text("Employee Management") | bold | hcenter,
                    separator(),
                    vbox(std::move(rows)),
                    separator(),
                    field("Employee ID:", idIn),
                    field("First name:", firstIn),
                    field("Last name:", lastIn),
                    field("Salary (blank = keep):", salaryIn),
                    field("Role detail:", detailIn),
                    hbox({text("Role (add only):") | size(WIDTH, EQUAL, 24), roleToggle->Render()}),
                    hbox({text("Default shift:") | size(WIDTH, EQUAL, 24), shiftToggle->Render()}),
                    separator(),
                    hbox({addBtn->Render(), text(" "), modBtn->Render(), text(" "), shiftBtn->Render()}),
                    hbox({termBtn->Render(), text(" "), viewBtn->Render(), text(" "), backBtn->Render()}),
                    separator(),
                    messageElement()}) |
                border;
    });
}
