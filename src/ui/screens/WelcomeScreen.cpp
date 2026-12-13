#include "ui/screens/WelcomeScreen.h"

#include <string_view>

#include "ui/Fonts.h"
#include "ui/PageTitle.h"
#include "ui/Text.h"

namespace ui {

void WelcomeScreen::onEnter() {
  card_ = app().cardReadable();
  laidOutWidth_ = 0;
  top_ = 0;
}

void WelcomeScreen::draw(Display& display, const Rect& area) {
  const Font& body = font(FontSize::Text);
  int y = area.y + drawPageTitle(display, area, t().get("welcome.title"));
  const int width = area.w - 12;
  if (laidOutWidth_ != width) {
    laidOutWidth_ = width;
    lines_.clear();
    std::string words = card_ ? std::string() : t().get("welcome.no-card") + "\n\n";
    words += t().get("welcome.card") + "\n\n" + t().get("welcome.wifi") + "\n\n" + t().get("welcome.tiles");
    for (std::string_view line : text::wrap(body, words, width)) lines_.emplace_back(line);
  }
  if (top_ >= lines_.size()) top_ = lines_.empty() ? 0 : lines_.size() - 1;
  size_t shown = 0;
  for (size_t i = top_; i < lines_.size(); ++i) {
    if (y + body.lineHeight() > area.bottom()) break;
    text::draw(display, body, area.x + 6, y, lines_[i]);
    y += body.lineHeight();
    ++shown;
  }
  visible_ = shown > 0 ? shown : 1;
}

SoftKeys WelcomeScreen::keys() {
  SoftKeys keys;
  keys.action = t().get("key.close");
  keys.scroll = lines_.size() > visible_;
  return keys;
}

void WelcomeScreen::close() {
  if (app().cardReadable()) app().markWelcomeSeen();
  nav().back();
}

bool WelcomeScreen::onInput(const Input& input, const Rect& area) {
  (void)area;
  if (input.isKey(Key::Select) || input.isKey(Key::Back)) {
    close();
    return true;
  }
  const size_t step = input.swipe && visible_ > 2 ? visible_ - 1 : 1;
  if (input.isKey(Key::Down)) {
    if (top_ + visible_ < lines_.size()) top_ += step;
    return true;
  }
  if (input.isKey(Key::Up)) {
    top_ = top_ > step ? top_ - step : 0;
    return true;
  }
  return false;
}

}  // namespace ui
