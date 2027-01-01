// What the lamp remembers between restarts, kept in Preferences under "ringlamp".
#pragma once
#include <Arduino.h>
#include <Preferences.h>

#include "ring/layout.h"

struct Settings {
  String ssid, pass, city, text;
  float lat = 0, lon = 0;
  bool placed = false;       // lat and lon are known
  int32_t utcOffset = 0;     // seconds, from the weather service or the phone
  bool fahrenheit = false;
  int bright = RING_BRIGHT_DEF, nightBright = 25, nightFrom = 23, nightTo = 7;
  int limitMa = RING_MA_DEF, speed = 12;  // the board profile (ring/board.h) gives both defaults
  int fire = 50;             // intensity of the fire effects, 0 to 100
  ring::Layout layout;
};
extern Settings cfg;

namespace settings {
void load();
Preferences& store();  // for saving a changed setting
void saveWifi(const String& ssid, const String& pass);
}  // namespace settings
