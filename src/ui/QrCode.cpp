#include "ui/QrCode.h"

#include <algorithm>

#include "ui/qr/qrcodegen.hpp"

namespace ui {

namespace {

constexpr int kQuietModules = 2;   // the standard asks for 4; 2 reads fine on white e-ink and leaves room

std::string escaped(const std::string& s) {
  std::string out;
  for (char c : s) {
    if (c == '\\' || c == ';' || c == ',' || c == ':' || c == '"') out += '\\';
    out += c;
  }
  return out;
}

}  // namespace

std::string wifiQrText(const std::string& ssid, const std::string& password) {
  if (password.empty()) return "WIFI:T:nopass;S:" + escaped(ssid) + ";;";
  return "WIFI:T:WPA;S:" + escaped(ssid) + ";P:" + escaped(password) + ";;";
}

bool drawQrCode(Display& display, const Rect& box, const std::string& text) {
  if (text.empty() || box.empty()) return false;
  const qrcodegen::QrCode qr = qrcodegen::QrCode::encodeText(text.c_str(), qrcodegen::QrCode::Ecc::MEDIUM);
  const int modules = qr.getSize() + 2 * kQuietModules;
  const int scale = std::min(box.w, box.h) / modules;
  if (scale < 2) return false;
  const int side = modules * scale;
  const int x0 = box.x + (box.w - side) / 2 + kQuietModules * scale;
  const int y0 = box.y + (box.h - side) / 2 + kQuietModules * scale;
  for (int y = 0; y < qr.getSize(); ++y)
    for (int x = 0; x < qr.getSize(); ++x)
      if (qr.getModule(x, y)) display.fillRect({x0 + x * scale, y0 + y * scale, scale, scale}, true);
  return true;
}

}  // namespace ui
