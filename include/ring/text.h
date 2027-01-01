// Scrolling and still text, and signs.
#pragma once
#include <limits.h>
#include <math.h>
#include <stdint.h>

#include "canvas.h"
#include "color.h"
#include "strip.h"

namespace ring {

const int GAP = 3;  // empty columns between the end of a text and its start
// Text is 7 rows high and sits on the bottom 7 rows. The row above it is for a view's line: the sign's line, the
// timer's bar, DONE's pulsing row.
const int TEXT_TOP = 1, LINE_ROW = 0;

// The text goes round without end. A text longer than the ring changes at the seam, at the back.
inline int loopLength(int textColumns) { return textColumns + GAP < W ? W : textColumns + GAP; }

// Where the text is, counted in loop positions: canvas column x shows position x + step, so the text moves towards
// column 0 and comes in at column 31, beside the seam. Only positions from `from` up to, but not including, `to` are fed
// in: the others are dark. That is how text arrives at the seam (from = 0) and runs away to it (to = where it stopped).
const long FED_FROM_ANY = LONG_MIN, FED_TO_ANY = LONG_MAX;
// The step at which an arriving text starts: its first column is GAP columns beyond the seam, so that it comes in
// GAP blank columns behind text that started leaving at the same moment.
const long ENTER_STEP = -(W + GAP);
// `part`, 0 to 1, is how far it is towards the next step: pixels fade from one column to the next.
inline void scroll(Canvas& c, const Strip& s, long step, float part = 0, float k = 1, long from = FED_FROM_ANY, long to = FED_TO_ANY) {
  const RGB dark = {0, 0, 0};
  int len = loopLength(s.n);
  for (int x = 0; x < W; x++) {
    long p = x + step;
    int i = (int)(p % len);
    if (i < 0) i += len;
    int j = (i + 1) % len;
    uint8_t here = i < s.n && p >= from && p < to ? s.bits[i] : 0;
    uint8_t next = j < s.n && p + 1 >= from && p + 1 < to ? s.bits[j] : 0;
    for (int y = 0; y < 7; y++) {
      bool a = here >> y & 1, b = next >> y & 1;
      if (a || b) c.set(x, TEXT_TOP + y, scale(mix(a ? s.color[i] : dark, b ? s.color[j] : dark, part), k));
    }
  }
}
// How far a text has scrolled after `ms` at `speed` columns a second, starting from step `start`.
// In whole numbers, so it stays smooth after days.
struct Scrolled {
  long step;
  float part;
};
inline Scrolled scrolled(uint32_t ms, int speed, long start = 0) {
  uint64_t moved = (uint64_t)ms * speed;  // in thousandths of a column
  return {start + (long)(moved / 1000), (moved % 1000) / 1000.0f};
}
// Scrolls by time, at `speed` columns a second, from step `start`, feeding only positions from `from` up to `to`.
inline void scrollFor(Canvas& c, const Strip& s, uint32_t ms, int speed, float k = 1, long start = 0, long from = FED_FROM_ANY, long to = FED_TO_ANY) {
  Scrolled at = scrolled(ms, speed, start);
  scroll(c, s, at.step, at.part, k, from, to);
}
// The text stands still, once in front and once at the back. A flat display has no back, so it gets only the front copy.
inline void still(Canvas& c, const Strip& s, float k = 1) {
  const int copies = FLAT ? 1 : 2;
  for (int copy = 0; copy < copies; copy++) {
    int left = (copy ? 0 : FRONT) - s.n / 2;
    for (int i = 0; i < s.n; i++)
      for (int y = 0; y < 7; y++)
        if (s.bits[i] >> y & 1) c.set(left + i, TEXT_TOP + y, scale(s.color[i], k));
  }
}
// About as many columns as can be read from one side, and no more than the display is wide.
const int STILL_MAX = W < 12 ? W : 12;

// A slow swell between 35% and 100%, once every 3 seconds.
inline float swell(uint32_t ms) { return 0.675f + 0.325f * sinf(ms * 6.2831853f / 3000.0f); }

enum Fx { FX_SCROLL = 0, FX_STEADY = 1, FX_PULSE = 2 };

}  // namespace ring
