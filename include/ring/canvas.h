// The ring's pixels, as columns round and rows down.
#pragma once
#include <string.h>

#include "color.h"

namespace ring {

const int W = 32;           // columns around the ring
const int H = 8;            // rows, 0 at the top
const int FRONT = 16;       // the front is the line between columns 15 and 16. The seam (31 to 0) is at the back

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

}  // namespace ring
