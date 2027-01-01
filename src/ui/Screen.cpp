/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : Screen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/Screen.h"

#include "core/Util.h"
#include "ui/App.h"

// NOTE: no "using namespace ftxui" here, because ftxui has its own class
// called Screen that would clash with our Screen base class.

void Screen::setMessage(const std::string& text, bool ok) {
    message_ = text;
    ok_ = ok;
}

void Screen::clearMessage() {
    message_.clear();
    ok_ = true;
}

ftxui::Element Screen::messageElement() const {
    if (message_.empty()) return ftxui::text(" ");
    const auto& pal = app_.settings().palette();
    std::string prefix = ok_ ? "✓ " : "✗ ";
    ftxui::Elements lines;
    auto splitLines = Util::split(message_, '\n');
    for (size_t i = 0; i < splitLines.size(); ++i) {
        lines.push_back(ftxui::text((i == 0 ? prefix : "  ") + splitLines[i]));
    }
    return ftxui::vbox(std::move(lines)) |
           ftxui::color(ok_ ? pal.success : pal.error) |
           ftxui::borderLight;
}

bool Screen::requireManager() {
    if (app_.auth().canManage()) return true;
    setMessage("Permission denied: only Admin or Manager can do this.", false);
    return false;
}

ftxui::Element Screen::field(const std::string& label, const ftxui::Component& input) {
    return ftxui::hbox({ftxui::text(label) | ftxui::size(ftxui::WIDTH, ftxui::EQUAL, 24),
            input->Render() | ftxui::flex});
}

std::string Screen::padRight(const std::string& s, size_t width) {
    return s.size() >= width ? s.substr(0, width) : s + std::string(width - s.size(), ' ');
}

ftxui::ButtonOption Screen::btnOption(BtnVariant variant) {
  ftxui::ButtonOption opt;
  opt.transform = [variant](const ftxui::EntryState& s) {
    auto label = ftxui::text(" " + s.label + " ");
    bool active = s.focused || s.active;
    if (variant == BtnVariant::Compact) {
      if (active) {
        return label | ftxui::bold | ftxui::bgcolor(ftxui::Color::White) |
               ftxui::color(ftxui::Color::Black);
      }
      return label | ftxui::dim;
    }

    ftxui::Color accent = ftxui::Color::White;
    if (variant == BtnVariant::Primary) accent = ftxui::Color::Cyan;
    else if (variant == BtnVariant::Danger) accent = ftxui::Color::Red;

    auto pill = label | ftxui::center | ftxui::size(ftxui::WIDTH, ftxui::GREATER_THAN, 14);
    if (active) {
      return ftxui::hbox({ftxui::text("▸ "), pill}) |
             ftxui::bold | ftxui::bgcolor(accent) | ftxui::color(ftxui::Color::Black);
    }
    return pill | ftxui::bgcolor(ftxui::Color::GrayDark) | ftxui::color(accent);
  };
  return opt;
}
