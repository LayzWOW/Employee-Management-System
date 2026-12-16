/*****************************************************************
 * Class    : Screen (abstract UI base class)
 * Module   : User Interface
 * Implemented by : Daryl Harry Bennet (107952)
 * AI usage : see AI_USAGE.md
 *
 * OO notes : Every UI page is a subclass of Screen and overrides
 *            getName(), build() and onEnter().  Each screen only
 *            talks to the manager classes of its own module through
 *            the App object (low coupling, high cohesion).
 *****************************************************************/
#pragma once
#include <string>

#include <ftxui/component/component.hpp>
#include <ftxui/dom/elements.hpp>

class App;

class Screen {
 public:
  explicit Screen(App& app) : app_(app) {}
  virtual ~Screen() = default;

  virtual std::string getName() const = 0;
  virtual ftxui::Component build() = 0;  // create the FTXUI component tree once
  virtual void onEnter() { clearMessage(); }  // called every time the page is opened

 protected:
  void setMessage(const std::string& text, bool ok);
  void clearMessage();
  ftxui::Element messageElement() const;
  bool requireManager();  // sets an error message and returns false when not allowed

  enum class BtnVariant { Normal, Primary, Danger, Compact };

  static ftxui::Element field(const std::string& label, const ftxui::Component& input);
  static std::string padRight(const std::string& s, size_t width);
  static ftxui::ButtonOption btnOption(BtnVariant variant = BtnVariant::Normal);

  App& app_;

 private:
  std::string message_;
  bool ok_ = true;
};
