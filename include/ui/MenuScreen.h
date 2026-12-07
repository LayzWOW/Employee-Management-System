/*****************************************************************
 * Class    : MenuScreen
 * Module   : Main menu (role based)
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#pragma once
#include <vector>

#include "ui/Screen.h"

class MenuScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Main Menu"; }
  ftxui::Component build() override;
  void onEnter() override;

 private:
  void select();
  std::vector<std::string> entries_;
  int selected_ = 0;
};
