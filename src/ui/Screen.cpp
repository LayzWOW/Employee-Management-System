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
    ftxui::Elements lines;
    for (const auto& line : Util::split(message_, '\n')) lines.push_back(ftxui::text(line));
    return ftxui::vbox(std::move(lines)) | ftxui::color(ok_ ? ftxui::Color::Green : ftxui::Color::Red);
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
