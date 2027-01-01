// Drawing a countdown.
#pragma once
#include <stdint.h>
#include <stdio.h>

#include "canvas.h"
#include "color.h"
#include "strip.h"
#include "text.h"

namespace ring {

// A bar on the line row, above the number. Its last pixel fades as the bar gets shorter.
// On a ring: 16 long, centered on the front and repeated at the back. On a flat display: one bar across the full width.
inline void bar(Canvas& c, float part, RGB color) {
  const int len = FLAT ? W : 16, start = FLAT ? 0 : FRONT - 8, copies = FLAT ? 1 : 2;
  float lit = part * len;
  for (int copy = 0; copy < copies; copy++)
    for (int i = 0; i < lit && i < len; i++) c.set(start + copy * len + i, LINE_ROW, scale(color, lit - i));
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
  if (s.n > W) {  // too wide for a narrow display: the 3x7 digits fit any number up to 99 in 7 columns
    s.clear();
    s.digits(text, color);
  }
  still(c, s);
  bar(c, part, color);
}

}  // namespace ring
