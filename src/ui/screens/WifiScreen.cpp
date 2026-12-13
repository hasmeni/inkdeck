#include "ui/screens/WifiScreen.h"

#include <string_view>

#include "ui/Fonts.h"
#include "ui/PageTitle.h"
#include "ui/QrCode.h"
#include "ui/Text.h"
#include "ui/Wording.h"

#include <algorithm>
#include <vector>

namespace ui {

namespace {

constexpr WifiMode kModes[3] = {WifiMode::Station, WifiMode::AccessPoint, WifiMode::Off};
constexpr int kDetailGap = 4;

bool running(WifiPhase phase) { return phase != WifiPhase::Off && phase != WifiPhase::Failed; }

}  // namespace

void WifiScreen::rebuild() {
  const WifiPhase phase = state().wifiPhase;
  const bool station = phase == WifiPhase::Connecting || phase == WifiPhase::Connected;
  const bool accessPoint = phase == WifiPhase::AccessPoint;
  rows_.setRows({{t().get("wifi.home-network"), "", station},
                 {t().get("wifi.access-point"), "", accessPoint},
                 {t().get("wifi.off"), "", !running(phase)}});
}

Rect WifiScreen::rowsArea(const Rect& area) {
  const int header = pageTitleHeight(area, t().get("wifi.title"));
  return {area.x, area.y + header, area.w, area.h - header};
}

// What goes under the buttons, one paragraph per line.
std::string WifiScreen::details() {
  const AppCore::State& s = state();
  std::string text;
  const auto line = [&](const std::string& words) {
    if (!text.empty()) text += '\n';
    text += words;
  };
  const std::string reason = wording::wifiReason(s.wifiReason, t());
  if (s.wifiPhase == WifiPhase::Failed || (!running(s.wifiPhase) && !reason.empty())) {
    line(reason.empty() ? t().get("wifi.failed") : reason);
    if (s.wifiPhase == WifiPhase::Failed) line(t().get("wifi.try-access-point"));
  } else if (s.wifiPhase == WifiPhase::Connecting) {
    line(t().get("wifi.connecting", {{"ssid", s.wifiSsid.c_str()}}));
  } else if (running(s.wifiPhase)) {
    // Inkdeck: what the page is for, first, so nobody misses that the device does more from a browser.
    if (s.wifiPhase != WifiPhase::Connecting) line(t().get("wifi.more"));
    line(t().get("wifi.network", {{"ssid", s.wifiSsid.c_str()}}));
    if (s.wifiPhase == WifiPhase::AccessPoint) line(t().get("wifi.password", {{"password", s.wifiPassword.c_str()}}));
    if (!s.wifiAddress.empty()) line(t().get("wifi.page", {{"address", s.wifiAddress.c_str()}}));
    // Inkdeck: the name address on a home network, and the page's own password.
    if (s.wifiPhase == WifiPhase::Connected) line(t().get("wifi.page-name", {{"name", "inkdeck.local"}}));
    // Inkdeck: without a readable card there is no web password, and the page stays locked: the line says why.
    if (!app().webPassword().empty()) line(t().get("wifi.web-password", {{"password", app().webPassword().c_str()}}));
    else line(t().get("wifi.no-web-password"));
    if (s.externalPower) line(t().get("wifi.on-charging"));
    else line(t().get("wifi.off-in", {{"n", static_cast<int>((s.wifiSecondsLeft + 59) / 60)}}));
    if (!s.wifiAddress.empty()) line(t().get("wifi.qr-hint"));
  } else {
    line(t().get("wifi.is-off"));
  }
  return text;
}

Rect WifiScreen::detailsArea(const Rect& area) {
  const Rect rowsRect = rowsArea(area);
  const int y = rowsRect.y + 3 * (rows_.rowHeight() + 4) + kDetailGap;
  return {area.x, y, area.w, area.bottom() - y};
}

void WifiScreen::drawQr(Display& display, const Rect& area) {
  const AppCore::State& s = state();
  const int top = area.y + drawPageTitle(display, area, t().get("wifi.qr-title"));
  const Font& small = font(FontSize::Small);
  const Rect box{area.x, top, area.w, area.bottom() - top};
  if (!running(s.wifiPhase) || s.wifiAddress.empty()) {
    int y = box.y + 12;
    for (std::string_view line : text::wrap(font(FontSize::Text), t().get("wifi.qr-off"), area.w - 16)) {
      text::draw(display, font(FontSize::Text), area.x + 8, y, line);
      y += font(FontSize::Text).lineHeight();
    }
    return;
  }
  const std::string page = "http://" + s.wifiAddress;
  struct Code {
    std::string text, label;
  };
  std::vector<Code> codes;
  if (s.wifiPhase == WifiPhase::AccessPoint)
    codes.push_back({wifiQrText(s.wifiSsid, s.wifiPassword), t().get("wifi.qr-join", {{"ssid", s.wifiSsid.c_str()}})});
  codes.push_back({page, t().get("wifi.qr-page")});
  // Side by side when there are two: each half of the width, a label under each.
  const int labelHeight = 2 * small.lineHeight() + 4;
  const int w = box.w / (int)codes.size();
  for (size_t i = 0; i < codes.size(); ++i) {
    const Rect cell{box.x + (int)i * w, box.y + 4, w, std::min(w, box.h - labelHeight - 4)};
    drawQrCode(display, cell, codes[i].text);
    int y = cell.bottom() + 2;
    for (std::string_view line : text::wrap(small, codes[i].label, w - 6)) {
      text::drawCentered(display, small, {cell.x, y, cell.w, small.lineHeight()}, y, line);
      y += small.lineHeight();
    }
  }
  // The page's address and the web password in words too, for a phone without a camera.
  int y = box.y + 4 + std::min(w, box.h - labelHeight - 4) + labelHeight + 6;
  std::string words = page;
  if (!app().webPassword().empty()) words += "\n" + t().get("wifi.web-password", {{"password", app().webPassword().c_str()}});
  for (std::string_view line : text::wrap(small, words, area.w - 12)) {
    if (y + small.lineHeight() > area.bottom()) break;
    text::drawCentered(display, small, area, y, line);
    y += small.lineHeight();
  }
}

void WifiScreen::draw(Display& display, const Rect& area) {
  if (qr_) {
    drawQr(display, area);
    return;
  }
  rebuild();
  drawPageTitle(display, area, t().get("wifi.title"));
  const Rect rowsRect = rowsArea(area);
  rows_.draw(display, rowsRect);

  const Font& small = font(FontSize::Small);
  const std::string words = details();                                   // the lines are views into it
  int y = rowsRect.y + 3 * (rows_.rowHeight() + 4) + kDetailGap;
  for (std::string_view line : text::wrap(small, words, area.w - 12)) {
    if (y + small.lineHeight() > area.bottom()) break;
    text::draw(display, small, area.x + 6, y, line);
    y += small.lineHeight();
  }
}

SoftKeys WifiScreen::keys() {
  SoftKeys keys;
  keys.back = t().get("key.back");
  if (qr_) return keys;
  keys.action = t().get("key.choose");
  keys.scroll = true;
  return keys;
}

std::vector<Rect> WifiScreen::targets(const Rect& area) {
  if (qr_) return {};
  rebuild();
  std::vector<Rect> out = rows_.targets(rowsArea(area));
  out.push_back(detailsArea(area));
  return out;
}

bool WifiScreen::onInput(const Input& input, const Rect& area) {
  if (qr_) {
    // Back, or any key, leaves the codes; a touch too.
    if (input.kind == Input::Kind::Touch || input.kind == Input::Kind::Key || input.kind == Input::Kind::Text) qr_ = false;
    return true;
  }
  if (input.isKey(Key::Back)) {
    nav().back();
    return true;
  }
  if ((input.kind == Input::Kind::Text && (input.character == 'q' || input.character == 'Q')) ||
      (input.kind == Input::Kind::Touch && detailsArea(area).contains(input.x, input.y))) {
    qr_ = true;
    return true;
  }
  rebuild();
  bool chosen = false;
  const bool used = rows_.handle(input, rowsArea(area), &chosen);
  if (chosen) activate(rows_.selected());
  return used;
}

void WifiScreen::activate(size_t index) {
  if (index < 3) app().setWifiMode(kModes[index]);
}

}  // namespace ui
