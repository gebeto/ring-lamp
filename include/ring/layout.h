// How canvas pixels map to the panel's data line.
#pragma once
#include <stdint.h>

#include "board.h"
#include "canvas.h"

namespace ring {

// How the panel's single data line runs. Corners are as seen from outside, with the lamp upright.
enum Corner { TOP_LEFT = 0, TOP_RIGHT = 1, BOTTOM_LEFT = 2, BOTTOM_RIGHT = 3 };
struct Layout {  // the defaults come from the board profile: bottom right, zigzag, by columns on the ring
  uint8_t corner = RING_LAYOUT_CORNER;
  bool zigzag = RING_LAYOUT_ZIG;
  bool byRows = RING_LAYOUT_ROWS;
  uint8_t turn = 0;  // moves the picture this many columns round
};
inline int pixelIndex(const Layout& l, int x, int y) {
  x = (x + l.turn) % W;
  // The board's fixed row shift: down on the display whatever the corner; the bottom rows wrap to the top.
  y = (y + RING_LAYOUT_SHIFT) % H;
  if (l.corner == TOP_RIGHT || l.corner == BOTTOM_RIGHT) x = W - 1 - x;
  if (l.corner == BOTTOM_LEFT || l.corner == BOTTOM_RIGHT) y = H - 1 - y;
  if (l.byRows) return y * W + ((l.zigzag && (y & 1)) ? W - 1 - x : x);
  return x * H + ((l.zigzag && (x & 1)) ? H - 1 - y : y);
}

}  // namespace ring
