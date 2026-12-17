/*****************************************************************
 * Program  : Employee Management System (EMS) - terminal UI
 * File     : SettingsScreen.cpp
 * Implemented by : Izza Athirah binti Imam Bux Brohi (108104)
 * AI usage : see AI_USAGE.md
 *****************************************************************/
#include "ui/SettingsScreen.h"

#include "core/Settings.h"
#include "ui/App.h"

using namespace ftxui;

void SettingsScreen::onEnter() {
  clearMessage();
  selectedTheme_ = static_cast<int>(app_.settings().getTheme());
  showHints_ = app_.settings().getShowHints();
}

void SettingsScreen::saveSettings() {
  app_.settings().setTheme(static_cast<Theme>(selectedTheme_));
  app_.settings().setShowHints(showHints_);
  app_.settings().save();
  setMessage("Settings saved to settings.json.", true);
}

Component SettingsScreen::build() {
  auto themeRadio = Radiobox(&SettingsManager::themeNames(), &selectedTheme_);
  auto hintsCheck = Checkbox("Show keyboard hints", &showHints_);

  auto applyBtn = Button("Save & Apply", [this] { saveSettings(); }, btnOption(BtnVariant::Primary));
  auto backBtn = Button("Back", [this] { app_.navigate(Page::Menu); }, btnOption());

  auto layout = Container::Vertical({
      themeRadio,
      hintsCheck,
      Container::Horizontal({applyBtn, backBtn}),
  });

  return Renderer(layout, [=] {
    const auto& pal = SettingsManager::paletteFor(static_cast<Theme>(selectedTheme_));
    auto preview = vbox({
        text("Preview: " + pal.name) | bold | color(pal.accent),
        text("Normal text sample") | color(pal.fg),
        text("Muted hint sample") | color(pal.muted),
        hbox({text("OK ") | color(pal.success), text("ERR") | color(pal.error)}),
    });
    if (pal.hasCustomBg) preview = preview | bgcolor(pal.bg);
    preview = preview | border;

    return vbox({
               text("Settings") | bold | hcenter,
               separator(),
               hbox({
                   vbox({
                       text("Theme:") | bold,
                       themeRadio->Render(),
                       separator(),
                       hintsCheck->Render(),
                   }) | size(WIDTH, EQUAL, 28),
                   separator(),
                   preview | flex,
               }),
               separator(),
               hbox({applyBtn->Render(), text("  "), backBtn->Render()}) | hcenter,
               separator(),
               messageElement(),
               text("Esc goes back to menu.") | dim,
           }) |
           border | size(WIDTH, EQUAL, 66) | center;
  });
}
