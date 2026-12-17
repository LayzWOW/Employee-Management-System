/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Settings.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "core/Settings.h"

#include <fstream>
#include <sstream>
#include <utility>

#include "core/Util.h"

namespace {

std::string extractJsonValue(const std::string& content, const std::string& key) {
  std::string pat = "\"" + key + "\"";
  size_t pos = content.find(pat);
  if (pos == std::string::npos) return "";
  pos = content.find(':', pos + pat.size());
  if (pos == std::string::npos) return "";
  ++pos;
  while (pos < content.size() && (content[pos] == ' ' || content[pos] == '\t')) ++pos;
  if (pos >= content.size()) return "";
  if (content[pos] == '"') {
    size_t end = content.find('"', pos + 1);
    if (end == std::string::npos) return "";
    return content.substr(pos + 1, end - pos - 1);
  }
  size_t end = content.find_first_of(",}\r\n", pos);
  std::string raw = content.substr(pos, end == std::string::npos ? std::string::npos : end - pos);
  while (!raw.empty() && (raw.back() == ' ' || raw.back() == '\t')) raw.pop_back();
  return raw;
}

}  // namespace

SettingsManager::SettingsManager(std::string filePath) : filePath_(std::move(filePath)) {}

void SettingsManager::load() {
  std::ifstream in(filePath_);
  if (!in.is_open()) {
    save();
    return;
  }
  std::ostringstream ss;
  ss << in.rdbuf();
  std::string content = ss.str();

  std::string themeStr = extractJsonValue(content, "theme");
  if (!themeStr.empty()) theme_ = parseTheme(themeStr);

  std::string hintsStr = extractJsonValue(content, "showHints");
  if (hintsStr == "false") showHints_ = false;
  else if (hintsStr == "true") showHints_ = true;
}

void SettingsManager::save() const {
  std::vector<std::string> lines = {
      "{",
      "  \"theme\": \"" + themeToString(theme_) + "\",",
      "  \"showHints\": " + std::string(showHints_ ? "true" : "false"),
      "}"
  };
  Util::writeLines(filePath_, lines);
}

void SettingsManager::setTheme(Theme theme) {
  theme_ = theme;
}

void SettingsManager::setShowHints(bool show) {
  showHints_ = show;
}

const ThemePalette& SettingsManager::palette() const {
  return paletteFor(theme_);
}

const ThemePalette& SettingsManager::paletteFor(Theme theme) {
  static const ThemePalette kDefault = {
      "Default",
      ftxui::Color::Default,
      ftxui::Color::Default,
      ftxui::Color::Cyan,
      ftxui::Color::GrayDark,
      ftxui::Color::Green,
      ftxui::Color::Red,
      false,
  };
  static const ThemePalette kGruvbox = {
      "Gruvbox",
      ftxui::Color::RGB(40, 40, 40),      // #282828
      ftxui::Color::RGB(235, 219, 178),   // #ebdbb2
      ftxui::Color::RGB(250, 189, 47),    // #fabd2f
      ftxui::Color::RGB(146, 131, 116),   // #928374
      ftxui::Color::RGB(184, 187, 38),    // #b8bb26
      ftxui::Color::RGB(251, 73, 52),     // #fb4934
      true,
  };
  static const ThemePalette kDracula = {
      "Dracula",
      ftxui::Color::RGB(40, 42, 54),      // #282a36
      ftxui::Color::RGB(248, 248, 242),   // #f8f8f2
      ftxui::Color::RGB(189, 147, 249),   // #bd93f9
      ftxui::Color::RGB(98, 114, 164),    // #6272a4
      ftxui::Color::RGB(80, 250, 123),    // #50fa7b
      ftxui::Color::RGB(255, 85, 85),     // #ff5555
      true,
  };
  static const ThemePalette kNord = {
      "Nord",
      ftxui::Color::RGB(46, 52, 64),      // #2e3440
      ftxui::Color::RGB(236, 239, 244),   // #eceff4
      ftxui::Color::RGB(136, 192, 208),   // #88c0d0
      ftxui::Color::RGB(76, 86, 106),     // #4c566a
      ftxui::Color::RGB(163, 190, 140),   // #a3be8c
      ftxui::Color::RGB(191, 97, 106),    // #bf616a
      true,
  };
  static const ThemePalette kSolarized = {
      "Solarized Dark",
      ftxui::Color::RGB(0, 43, 54),       // #002b36
      ftxui::Color::RGB(131, 148, 150),   // #839496
      ftxui::Color::RGB(38, 139, 210),    // #268bd2
      ftxui::Color::RGB(88, 110, 117),    // #586e75
      ftxui::Color::RGB(133, 153, 0),     // #859900
      ftxui::Color::RGB(220, 50, 47),     // #dc322f
      true,
  };
  static const ThemePalette kOpenCodeBlack = {
      "OpenCode Black",
      ftxui::Color::RGB(10, 10, 10),      // #0a0a0a
      ftxui::Color::RGB(238, 238, 238),   // #eeeeee
      ftxui::Color::RGB(250, 178, 131),   // #fab283
      ftxui::Color::RGB(128, 128, 128),   // #808080
      ftxui::Color::RGB(127, 216, 143),   // #7fd88f
      ftxui::Color::RGB(224, 108, 117),   // #e06c75
      true,
  };

  switch (theme) {
    case Theme::Gruvbox: return kGruvbox;
    case Theme::Dracula: return kDracula;
    case Theme::Nord: return kNord;
    case Theme::SolarizedDark: return kSolarized;
    case Theme::OpenCodeBlack: return kOpenCodeBlack;
    case Theme::Default:
    default: return kDefault;
  }
}

const std::vector<std::string>& SettingsManager::themeNames() {
  static const std::vector<std::string> names = {
      "Default", "Gruvbox", "Dracula", "Nord", "Solarized Dark", "OpenCode Black"
  };
  return names;
}

std::string SettingsManager::themeToString(Theme theme) {
  return paletteFor(theme).name;
}

Theme SettingsManager::parseTheme(const std::string& name) {
  if (name == "Gruvbox") return Theme::Gruvbox;
  if (name == "Dracula") return Theme::Dracula;
  if (name == "Nord") return Theme::Nord;
  if (name == "Solarized Dark") return Theme::SolarizedDark;
  if (name == "OpenCode Black") return Theme::OpenCodeBlack;
  return Theme::Default;
}
