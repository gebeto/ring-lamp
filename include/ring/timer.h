// Drawing a countdown.
#pragma once
#include <stdint.h>
#include <stdio.h>

#include "canvas.h"
#include "color.h"
#include "strip.h"
#include "text.h"

namespace ring {

// A bar on the bottom row, repeated on the front and back halves. Its last pixel fades as the bar gets shorter.
inline void bar(Canvas& c, float part, RGB color) {
  float lit = part * 16;
  for (int half = 0; half < 2; half++)
    for (int i = 0; i < lit && i < 16; i++) c.set(FRONT - 8 + half * 16 + i, 7, scale(color, lit - i));
}
// Minutes left, then seconds for the last minute.
inline void drawTimer(Canvas& c, Strip& s, uint32_t leftMs, uint32_t totalMs) {
  uint32_t seconds = (leftMs + 999) / 1000;
  char text[8];
  RGB color;
  float part;
  if (seconds > 60) {
    uint32_t minutes = (seconds + 59) / 60;
    snprintf(text, sizeof text, "%u", (unsigned)minutes);
    color = minutes <= 5 ? hex(0xff7800) : hex(0x0078ff);
    part = (float)leftMs / totalMs;
  } else {
    snprintf(text, sizeof text, "%u", (unsigned)seconds);
    color = hex(0xff0000);
    part = leftMs / 60000.0f;
  }
  s.clear();
  s.text(text, color);
  still(c, s);
  bar(c, part, color);
}

}  // namespace ring
