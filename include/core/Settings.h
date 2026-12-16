#pragma once
#include <string>
#include <vector>

#include <ftxui/screen/color.hpp>

enum class Theme {
  Default = 0,
  Gruvbox,
  Dracula,
  Nord,
  SolarizedDark,
  OpenCodeBlack
};

struct ThemePalette {
  std::string name;
  ftxui::Color bg;
  ftxui::Color fg;
  ftxui::Color accent;
  ftxui::Color muted;
  ftxui::Color success;
  ftxui::Color error;
  bool hasCustomBg = false;
};

class SettingsManager {
 public:
  explicit SettingsManager(std::string filePath);

  void load();
  void save() const;

  Theme getTheme() const { return theme_; }
  void setTheme(Theme theme);

  bool getShowHints() const { return showHints_; }
  void setShowHints(bool show);

  const ThemePalette& palette() const;
  static const ThemePalette& paletteFor(Theme theme);
  static const std::vector<std::string>& themeNames();
  static std::string themeToString(Theme theme);
  static Theme parseTheme(const std::string& name);

 private:
  std::string filePath_;
  Theme theme_ = Theme::Default;
  bool showHints_ = true;
};
