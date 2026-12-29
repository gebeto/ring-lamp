// Brightness and the current limit.
#pragma once
#include <stdint.h>

#include "canvas.h"

namespace ring {

// Brightness, 0 to 255, then a limit on the estimated current.
// 20 mA for each full color of a pixel is on the high side for this kind of LED, and each draws about 1 mA when dark.
const float MA_PER_COLOR = 20, MA_IDLE = 1;
inline float estimateMa(const Canvas& c, float k) {
  uint32_t sum = 0;
  for (int y = 0; y < H; y++)
    for (int x = 0; x < W; x++) sum += c.px[y][x].r + c.px[y][x].g + c.px[y][x].b;
  return sum / 255.0f * MA_PER_COLOR * k + W * H * MA_IDLE;
}
inline float outputScale(const Canvas& c, int brightness, int limitMa) {
  float k = brightness / 255.0f;
  float idle = W * H * MA_IDLE;
  float lit = estimateMa(c, k) - idle;
  float room = limitMa - idle;
  if (room < 0) room = 0;
  if (lit > room) k *= room / lit;
  return k;
}

}  // namespace ring
