#include "ui/AppScreen.h"

#include "ui/Fonts.h"
#include "ui/Text.h"
#include "ui/Wording.h"

namespace ui {

void AppScreen::render(Display& display) {
  state_ = app().state();
  layout_ = ScreenLayout::standard(display.width(), display.height());
  display.fillRect({0, 0, display.width(), display.height()}, false);

  drawStatusBar(display, layout_.status, statusModelOf(state_), t());
  notice_ = wording::notice(state_.notice, app().profile().contacts, t(), layout_.alert.w - kAlertBarMargin);
  drawAlertBar(display, layout_.alert, notice_);

  draw(display, layout_.content);

  keys_ = keys();
  drawSoftKeys(display, layout_.softKeys, keys_);

  // Inkdeck: on a page that scrolls, the empty notice line says that a swipe scrolls (board/Cst66xx.h). Plain small
  // text, not the black bar of a notice; a notice takes the line when there is one.
  if (notice_.empty()) {
    const char* key = swipeHint();
    if (key) {
      const Font& small = font(FontSize::Small);
      const std::string words = text::ellipsize(small, t().get(key), layout_.alert.w - 8);
      text::drawCentered(display, small, layout_.alert, layout_.alert.y + (layout_.alert.h - small.lineHeight()) / 2, words);
    }
  }
}

const char* AppScreen::swipeHint() { return keys_.scroll ? "hint.swipe" : nullptr; }

bool AppScreen::handle(const Input& input) {
  state_ = app().state();
  if (input.kind == Input::Kind::Touch) {
    if (layout_.softKeys.contains(input.x, input.y)) {
      const std::optional<Key> key = softKeyAt(keys_, layout_.softKeys, input.x, input.y);
      if (!key) return false;
      Input pressed = Input::pressed(*key);
      pressed.softKey = true;
      return onInput(pressed, layout_.content);
    }
    if (!layout_.content.contains(input.x, input.y)) return false;
  }
  return onInput(input, layout_.content);
}

std::vector<TouchTarget> AppScreen::touchTargets() {
  std::vector<TouchTarget> out;
  const SoftKeySlots slots = softKeySlots(keys_, layout_.softKeys);
  if (!keys_.back.empty()) out.push_back({slots.back, Key::Back});
  if (keys_.scroll) {
    out.push_back({slots.up, Key::Up});
    out.push_back({slots.down, Key::Down});
  }
  if (!keys_.action.empty()) out.push_back({slots.action, Key::Select});
  for (const Rect& rect : targets(layout_.content)) out.push_back({rect, std::nullopt});
  return out;
}

}  // namespace ui
