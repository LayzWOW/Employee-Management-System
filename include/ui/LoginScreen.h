/*****************************************************************
 * Class    : LoginScreen
 * Module   : Login (shared entry, not owned by any member)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#pragma once
#include "ui/Screen.h"

class LoginScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Login"; }
  ftxui::Component build() override;
  void onEnter() override;

 private:
  void doLogin();
  void doRegister();
  std::string username_, password_, confirmPassword_;
  int mode_ = 0;  // 0 = Login, 1 = Register
  int roleIdx_ = 0;  // 0 = Staff, 1 = Manager, 2 = Admin
  std::vector<std::string> modeTabs_ = {"Login", "Register"};
  std::vector<std::string> roleNames_ = {"Staff", "Manager", "Admin"};
};
