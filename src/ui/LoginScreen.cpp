#include "ui/LoginScreen.h"

#include "ui/App.h"

using namespace ftxui;

void LoginScreen::onEnter() {
    clearMessage();
    username_.clear();
    password_.clear();
    confirmPassword_.clear();
    mode_ = 0;
    roleIdx_ = 0;
}

void LoginScreen::doLogin() {
    if (app_.auth().login(username_, password_)) {
        app_.navigate(Page::Menu);
    } else {
        password_.clear();
        setMessage("Wrong username or password.", false);
    }
}

void LoginScreen::doRegister() {
    if (password_ != confirmPassword_) {
        confirmPassword_.clear();
        setMessage("Passwords do not match.", false);
        return;
    }
    UserRole role = UserRole::Staff;
    if (roleIdx_ == 1) role = UserRole::Manager;
    else if (roleIdx_ == 2) role = UserRole::Admin;

    std::string err;
    if (app_.auth().registerUser(username_, password_, role, "", &err)) {
        password_.clear();
        confirmPassword_.clear();
        mode_ = 0;
        setMessage("Registered! You can now log in.", true);
    } else {
        setMessage(err, false);
    }
}

Component LoginScreen::build() {
    auto noHoverUnderline = [](InputState state) {
        if (state.is_placeholder) state.element |= dim;
        if (state.focused) state.element |= bold;
        return state.element;
    };

    InputOption userOpt;
    userOpt.multiline = false;
    userOpt.transform = noHoverUnderline;

    InputOption passOpt;
    passOpt.multiline = false;
    passOpt.password = true;
    passOpt.transform = noHoverUnderline;

    auto toggleOpt = MenuOption::Toggle();
    toggleOpt.entries_option.transform = [](const EntryState& state) {
        Element e = text(state.label);
        if (state.active) e = e | bold | inverted;
        else if (state.focused) e = e | bold;
        return e;
    };
    auto modeToggle = Menu(&modeTabs_, &mode_, toggleOpt);
    auto userIn = Input(&username_, "username", userOpt);
    auto passIn = Input(&password_, "password", passOpt);
    auto confirmIn = Input(&confirmPassword_, "confirm password", passOpt);
    auto roleRadio = Radiobox(&roleNames_, &roleIdx_);

    auto loginBtn = Button("Login", [this] { doLogin(); }, ButtonOption::Ascii());
    auto loginQuitBtn = Button("Quit", [this] { app_.quit(); }, ButtonOption::Ascii());
    auto regBtn = Button("Register", [this] { doRegister(); }, ButtonOption::Ascii());
    auto regQuitBtn = Button("Quit", [this] { app_.quit(); }, ButtonOption::Ascii());

    userIn |= CatchEvent([passIn](Event e) {
        if (e == Event::Return) {
            passIn->TakeFocus();
            return true;
        }
        return false;
    });
    passIn |= CatchEvent([this, confirmIn](Event e) {
        if (e == Event::Return) {
            if (mode_ == 1) {
                confirmIn->TakeFocus();
            } else {
                doLogin();
            }
            return true;
        }
        return false;
    });
    confirmIn |= CatchEvent([roleRadio](Event e) {
        if (e == Event::Return) {
            roleRadio->TakeFocus();
            return true;
        }
        return false;
    });

    auto loginActions = Container::Horizontal({loginBtn, loginQuitBtn});
    auto regPanel = Container::Vertical({
        confirmIn,
        roleRadio,
        Container::Horizontal({regBtn, regQuitBtn}),
    });

    auto bottomTab = Container::Tab({loginActions, regPanel}, &mode_);
    auto layout = Container::Vertical({modeToggle, userIn, passIn, bottomTab});

    return Renderer(layout, [=] {
        Elements rows = {
            text("Employee Management System") | bold | hcenter,
            separator(),
            modeToggle->Render() | hcenter,
            separator(),
            field("Username:", userIn),
            field("Password:", passIn),
        };
        if (mode_ == 1) {
            rows.push_back(field("Confirm:", confirmIn));
            rows.push_back(hbox({text("Role:     "), roleRadio->Render()}));
            rows.push_back(separator());
            rows.push_back(hbox({regBtn->Render(), text("  "), regQuitBtn->Render()}) | hcenter);
        } else {
            rows.push_back(separator());
            rows.push_back(hbox({loginBtn->Render(), text("  "), loginQuitBtn->Render()}) | hcenter);
        }
        rows.push_back(separator());
        rows.push_back(messageElement());
        rows.push_back(text("Demo: admin/admin123  manager/manager123  staff/staff123") | dim);
        rows.push_back(text("Use arrow keys + Enter. Esc goes back.") | dim);

        return vbox(std::move(rows)) | border | size(WIDTH, EQUAL, 64) | center;
    });
}
