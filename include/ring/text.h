// Scrolling and still text, and signs.
#pragma once
#include <math.h>
#include <stdint.h>

#include "canvas.h"
#include "color.h"
#include "strip.h"

namespace ring {

const int GAP = 3;  // empty columns between the end of a text and its start

// The text goes round without end. A text longer than the ring changes at the seam, at the back.
inline int loopLength(int textColumns) { return textColumns + GAP < W ? W : textColumns + GAP; }
// `part`, 0 to 1, is how far it is towards the next step: pixels fade from one column to the next.
inline void scroll(Canvas& c, const Strip& s, long step, float part = 0, float k = 1) {
  const RGB dark = {0, 0, 0};
  int len = loopLength(s.n);
  for (int x = 0; x < W; x++) {
    int i = (int)((x + step) % len), j = (i + 1) % len;
    uint8_t here = i < s.n ? s.bits[i] : 0, next = j < s.n ? s.bits[j] : 0;
    for (int y = 0; y < 7; y++) {
      bool a = here >> y & 1, b = next >> y & 1;
      if (a || b) c.set(x, y, scale(mix(a ? s.color[i] : dark, b ? s.color[j] : dark, part), k));
    }
  }
}
// Scrolls by time, at `speed` columns a second. In whole numbers, so it stays smooth after days.
inline void scrollFor(Canvas& c, const Strip& s, uint32_t ms, int speed, float k = 1) {
  uint64_t moved = (uint64_t)ms * speed;  // in thousandths of a column
  scroll(c, s, (long)(moved / 1000), (moved % 1000) / 1000.0f, k);
}
// The text stands still, once in front and once at the back.
inline void still(Canvas& c, const Strip& s, float k = 1) {
  for (int copy = 0; copy < 2; copy++) {
    int left = (copy ? 0 : FRONT) - s.n / 2;
    for (int i = 0; i < s.n; i++)
      for (int y = 0; y < 7; y++)
        if (s.bits[i] >> y & 1) c.set(left + i, y, scale(s.color[i], k));
  }
}
const int STILL_MAX = 12;  // about as many columns as can be read from one side

// A slow swell between 35% and 100%, once every 3 seconds.
inline float swell(uint32_t ms) { return 0.675f + 0.325f * sinf(ms * 6.2831853f / 3000.0f); }

enum Fx { FX_SCROLL = 0, FX_STEADY = 1, FX_PULSE = 2 };
inline void drawSign(Canvas& c, const Strip& s, RGB color, Fx fx, uint32_t ms, int speed) {
  float k = fx == FX_PULSE ? swell(ms) : 1;
  if (fx != FX_SCROLL && s.n <= STILL_MAX) still(c, s, k);
  else scrollFor(c, s, ms, speed, k);
  c.row(7, scale(color, 0.6f * k));
}

}  // namespace ring
