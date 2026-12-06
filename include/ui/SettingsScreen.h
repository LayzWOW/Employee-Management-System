#pragma once
#include "ui/Screen.h"

class SettingsScreen : public Screen {
 public:
  using Screen::Screen;
  std::string getName() const override { return "Settings"; }
  ftxui::Component build() override;
  void onEnter() override;

 private:
  void saveSettings();
  int selectedTheme_ = 0;
  bool showHints_ = true;
};
