/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : EmployeeScreen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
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
        const User* actor = app_.auth().getCurrentUser();
        app_.audit().log(actor ? actor->getUsername() : "system", "CREATE_EMPLOYEE", e.getId(), "", e.getFullName());
        app_.audit().save();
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
        const User* actor = app_.auth().getCurrentUser();
        app_.audit().log(actor ? actor->getUsername() : "system", "UPDATE_EMPLOYEE", id_, "", first_ + " " + last_);
        app_.audit().save();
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
        int cancelledLeaves = app_.leave().cancelPendingForEmployee(id_);
        int removedShifts = app_.roster().removeFutureAssignmentsForEmployee(id_, Util::today());
        const User* actor = app_.auth().getCurrentUser();
        app_.audit().log(actor ? actor->getUsername() : "system", "TERMINATE_EMPLOYEE", id_, "Active", "Terminated");
        app_.audit().save();
        confirmTerminate_ = false;
        setMessage("Employee " + id_ + " terminated (cancelled " + std::to_string(cancelledLeaves) +
                   " pending leaves, " + std::to_string(removedShifts) + " future shifts).", true);
    } catch (const std::exception& ex) {
        confirmTerminate_ = false;
        setMessage(ex.what(), false);
    }
}

void EmployeeScreen::onView() {
    const Employee* e = app_.employees().findEmployee(id_);
    if (!e) {
        setMessage("Employee " + id_ + " not found", false);
    } else {
        profileText_ = e->displayProfile();
        profileScroll_ = 0;
        showProfile_ = true;
        clearMessage();
    }
}

Component EmployeeScreen::build() {
    InputOption noUnderlineOpt;
    noUnderlineOpt.transform = [](InputState state) {
        if (state.is_placeholder) state.element |= dim;
        return state.element;
    };
    auto searchIn = Input(&searchQuery_, "search by ID, name, role, or status", noUnderlineOpt);
    auto idIn = Input(&id_, "EMP-10001", noUnderlineOpt);
    auto firstIn = Input(&first_, "first name", noUnderlineOpt);
    auto lastIn = Input(&last_, "last name", noUnderlineOpt);
    auto salaryIn = Input(&salary_, "e.g. 2500", noUnderlineOpt);
    auto detailIn = Input(&detail_, "cert expiry / team / workstation / toolset", noUnderlineOpt);
    auto toggleOpt = MenuOption::Toggle();
    toggleOpt.entries_option.transform = [](EntryState state) {
        Element e = text(state.label);
        if (state.active) {
            e |= bold;
        } else {
            e |= dim;
        }
        return e;
    };
    auto roleToggle = Menu(&roleNames_, &roleSel_, toggleOpt);
    auto shiftToggle = Menu(&shiftNames_, &shiftSel_, toggleOpt);

    auto prevBtn = Button("Prev", [this] { if (pageIndex_ > 0) --pageIndex_; }, btnOption(BtnVariant::Compact));
    auto nextBtn = Button("Next", [this] { ++pageIndex_; }, btnOption(BtnVariant::Compact));
    auto addBtn = Button("Add Employee", [this] { onAdd(); }, btnOption(BtnVariant::Primary));
    auto modBtn = Button("Modify Employee", [this] { onModify(); }, btnOption());
    auto shiftBtn = Button("Set Shift", [this] { onSetShift(); }, btnOption());
    auto termBtn = Button("Terminate Employee", [this] {
        if (!requireManager()) return;
        if (Util::trim(id_).empty()) {
            setMessage("Enter an Employee ID to terminate.", false);
            return;
        }
        confirmTerminate_ = true;
    }, btnOption(BtnVariant::Danger));
    auto confirmTermBtn = Button("Confirm Terminate", [this] { onTerminate(); }, btnOption(BtnVariant::Danger));
    auto cancelTermBtn = Button("Cancel", [this] { confirmTerminate_ = false; }, btnOption());
    auto closeProfileBtn = Button("Close", [this] { showProfile_ = false; }, btnOption());
    auto viewBtn = Button("View Profile", [this] { onView(); }, btnOption());
    auto backBtn = Button("Back", [this] { app_.navigate(Page::Menu); }, btnOption());

    auto mainLayout = Container::Vertical({searchIn, Container::Horizontal({prevBtn, nextBtn}),
            idIn, firstIn, lastIn, salaryIn, detailIn, roleToggle, shiftToggle,
            Container::Horizontal({addBtn, modBtn, shiftBtn, termBtn, viewBtn, backBtn})});
    auto modalLayout = Container::Horizontal({confirmTermBtn, cancelTermBtn});
    auto profileLayout = Container::Horizontal({closeProfileBtn});
    auto rootLayout = Container::Vertical({mainLayout, modalLayout, profileLayout});
    rootLayout |= CatchEvent([this, modalLayout, profileLayout](Event e) {
        if (confirmTerminate_) {
            if (e == Event::Escape) {
                confirmTerminate_ = false;
                return true;
            }
            return modalLayout->OnEvent(e);
        }
        if (showProfile_) {
            if (e == Event::Escape) {
                showProfile_ = false;
                return true;
            }
            if (e == Event::ArrowUp || (e.is_mouse() && e.mouse().button == Mouse::WheelUp)) {
                if (profileScroll_ > 0) --profileScroll_;
                return true;
            }
            if (e == Event::ArrowDown || (e.is_mouse() && e.mouse().button == Mouse::WheelDown)) {
                ++profileScroll_;
                return true;
            }
            return profileLayout->OnEvent(e);
        }
        return false;
    });

    return Renderer(rootLayout, [=] {
            Elements rows;
            rows.push_back(text(padRight("ID", 11) + padRight("Name", 18) + padRight("Role", 11) +
                        padRight("Shift", 11) + padRight("Salary", 10) + "Status") | bold);
            auto all = app_.employees().getAllEmployees();
            std::vector<const Employee*> filtered;
            std::string q = Util::trim(searchQuery_);
            for (char& c : q) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            for (const Employee* e : all) {
                if (q.empty()) {
                    filtered.push_back(e);
                } else {
                    std::string hay = e->getId() + " " + e->getFullName() + " " + e->getRoleName() +
                                      " " + Types::toString(e->getStatus());
                    for (char& c : hay) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                    if (hay.find(q) != std::string::npos) filtered.push_back(e);
                }
            }
            constexpr int kPageSize = 5;
            int total = static_cast<int>(filtered.size());
            int maxPage = total > 0 ? (total - 1) / kPageSize : 0;
            if (pageIndex_ > maxPage) pageIndex_ = maxPage;
            int start = pageIndex_ * kPageSize;
            int end = std::min(total, start + kPageSize);
            for (int i = start; i < end; ++i) {
                const Employee* e = filtered[static_cast<size_t>(i)];
                auto row = text(padRight(e->getId(), 11) + padRight(e->getFullName(), 18) + padRight(e->getRoleName(), 11) +
                        padRight(Types::toString(e->getDefaultShift()), 11) + padRight(Util::money(e->getSalary()), 10) +
                        Types::toString(e->getStatus()));
                rows.push_back(e->isActive() ? row : row | dim);
            }
            std::string pageInfo = total == 0
                ? "Showing 0 of 0"
                : "Showing " + std::to_string(start + 1) + "-" + std::to_string(end) + " of " + std::to_string(total);

            auto mainDoc = vbox({text("Employee Management") | bold | hcenter,
                    separator(),
                    field("Search:", searchIn),
                    vbox(std::move(rows)),
                    hbox({text(pageInfo) | dim, filler(), prevBtn->Render(), text(" "), nextBtn->Render()}),
                    separator(),
                    field("Employee ID:", idIn),
                    field("First name:", firstIn),
                    field("Last name:", lastIn),
                    field("Salary (blank = keep):", salaryIn),
                    field("Role detail:", detailIn),
                    hbox({text("Role (add only):") | size(WIDTH, EQUAL, 24), roleToggle->Render()}),
                    hbox({text("Default shift:") | size(WIDTH, EQUAL, 24), shiftToggle->Render()}),
                    separator(),
                    hbox({addBtn->Render(), text(" "), modBtn->Render(), text(" "), shiftBtn->Render(),
                          text(" "), termBtn->Render(), text(" "), viewBtn->Render(), text(" "), backBtn->Render()}),
                    separator(),
                    messageElement()}) |
                border;

            if (confirmTerminate_) {
                auto modal = vbox({
                    text("Confirm Termination") | bold | hcenter,
                    separator(),
                    text("Terminate employee " + id_ + "?"),
                    text("Pending leaves and future shifts will be cancelled.") | dim,
                    separator(),
                    hbox({confirmTermBtn->Render(), text(" "), cancelTermBtn->Render()}) | hcenter,
                }) | border | bgcolor(Color::Black) | color(Color::White) | clear_under;
                return dbox({mainDoc, center(modal)});
            }
            if (showProfile_) {
                auto lines = Util::split(profileText_, '\n');
                constexpr int kViewRows = 12;
                int totalLines = static_cast<int>(lines.size());
                int maxScroll = std::max(0, totalLines - kViewRows);
                if (profileScroll_ > maxScroll) profileScroll_ = maxScroll;
                Elements body;
                for (int i = profileScroll_; i < std::min(totalLines, profileScroll_ + kViewRows); ++i) {
                    body.push_back(text(lines[static_cast<size_t>(i)]));
                }
                auto modal = vbox({
                    text("Employee Profile (Up/Down or Wheel to scroll)") | bold | hcenter,
                    separator(),
                    vbox(std::move(body)) | size(HEIGHT, EQUAL, kViewRows) | size(WIDTH, GREATER_THAN, 50),
                    separator(),
                    hbox({text(std::to_string(profileScroll_ + 1) + "-" +
                               std::to_string(std::min(totalLines, profileScroll_ + kViewRows)) +
                               " / " + std::to_string(totalLines)) | dim,
                          filler(), closeProfileBtn->Render()}),
                }) | border | bgcolor(Color::Black) | color(Color::White) | clear_under;
                return dbox({mainDoc, center(modal)});
            }
            return mainDoc;
    });
}
