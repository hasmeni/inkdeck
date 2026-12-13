#pragma once

// Inkdeck: a QR code drawn on the panel, for the Wi-Fi screen. The code itself comes from Nayuki's generator
// (src/ui/qr/, MIT, fetched by scripts/import_qrcodegen.py), at error correction level M; this draws its modules
// as black squares, as large as fit into `box`, centred, with the quiet zone of white the readers need around it.

#include <string>

#include "ui/Display.h"

namespace ui {

// Draws `text` as a QR code into `box`. False, and nothing drawn, when the text does not fit a code that is
// at least two pixels per module in the box.
bool drawQrCode(Display& display, const Rect& box, const std::string& text);

// The text of a QR code that joins a Wi-Fi network ("WIFI:T:WPA;S:...;P:...;;"), with the characters the format
// reserves escaped. An empty password gives an open network.
std::string wifiQrText(const std::string& ssid, const std::string& password);

}  // namespace ui
