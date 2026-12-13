#pragma once

// Inkdeck: the welcome page, shown on top of the home screen at start until it is closed once with a readable card
// in (app/AppCore.h, welcomeSeen). It says what a new owner needs before anything else: the FAT32 card, put in while
// the device is off, the format the Write tile offers for an unreadable card, and the Wi-Fi tile with the hotspot
// and the web page and where their passwords are shown. Without a readable card it starts with that.
//
// The text scrolls with $ / mic and swipes; Close (or Enter, or Back) closes it.

#include <string>
#include <vector>

#include "ui/AppScreen.h"

namespace ui {

class WelcomeScreen : public AppScreen {
public:
  using AppScreen::AppScreen;

  void onEnter() override;

protected:
  void draw(Display& display, const Rect& area) override;
  SoftKeys keys() override;
  bool onInput(const Input& input, const Rect& area) override;

private:
  void close();

  bool card_ = false;
  std::vector<std::string> lines_;
  int laidOutWidth_ = 0;
  size_t top_ = 0;
  size_t visible_ = 1;
};

}  // namespace ui
