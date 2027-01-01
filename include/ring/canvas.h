// The ring's pixels, as columns round and rows down.
#pragma once
#include <string.h>

#include "board.h"
#include "color.h"

namespace ring {

const int W = RING_W;       // columns around the ring (or across a flat panel)
const int H = RING_H;       // rows, 0 at the top
const int FRONT = W / 2;    // the front is the line between columns W/2-1 and W/2. The seam (W-1 to 0) is at the back
constexpr bool FLAT = RING_FLAT;  // a flat panel: seen from the front only, and the seam is its two side edges

struct Canvas {
  RGB px[H][W];
  void clear() { memset(px, 0, sizeof px); }
  void set(int x, int y, RGB c) {
    if (y < 0 || y >= H) return;
    x %= W;
    if (x < 0) x += W;
    px[y][x] = c;
  }
  void row(int y, RGB c) { for (int x = 0; x < W; x++) set(x, y, c); }
};

// Two pictures as one: each pixel keeps the brighter of the two values of red, green and blue.
inline void merge(Canvas& into, const Canvas& from) {
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      RGB& a = into.px[y][x];
      const RGB& b = from.px[y][x];
      if (b.r > a.r) a.r = b.r;
      if (b.g > a.g) a.g = b.g;
      if (b.b > a.b) a.b = b.b;
    }
}
// Scales every pixel by k, 0 to 1.
inline void dim(Canvas& c, float k) {
  if (k >= 1) return;
  if (k <= 0) { c.clear(); return; }
  uint32_t part = (uint32_t)(k * 256 + 0.5f);
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) {
      RGB& p = c.px[y][x];
      p = {(uint8_t)(p.r * part >> 8), (uint8_t)(p.g * part >> 8), (uint8_t)(p.b * part >> 8)};
    }
}
// Moves the picture down by `rows`, which may be a fraction: between whole rows each pixel blends the two rows above it.
// Rows that come in from above the top are dark. In whole numbers, as the board has no floating-point hardware.
inline void slide(Canvas& c, float rows) {
  if (rows <= 0) return;
  if (rows >= H) { c.clear(); return; }
  int whole = (int)rows;
  uint32_t part = (uint32_t)((rows - whole) * 256 + 0.5f), keep = 256 - part;  // in 1/256ths
  const RGB dark = {0, 0, 0};
  for (int y = H - 1; y >= 0; y--)  // from the bottom up, so that the rows read are not yet moved
    for (int x = 0; x < W; x++) {
      int a = y - whole, b = a - 1;
      RGB p = a >= 0 ? c.px[a][x] : dark, q = b >= 0 ? c.px[b][x] : dark;
      c.px[y][x] = {(uint8_t)((p.r * keep + q.r * part) >> 8), (uint8_t)((p.g * keep + q.g * part) >> 8), (uint8_t)((p.b * keep + q.b * part) >> 8)};
    }
}

}  // namespace ring
