// Colors: RGB values and ways to mix them.
#pragma once
#include <math.h>
#include <stdint.h>

namespace ring {

struct RGB { uint8_t r, g, b; };
inline RGB hex(uint32_t c) { return {(uint8_t)(c >> 16), (uint8_t)(c >> 8), (uint8_t)c}; }
inline RGB scale(RGB c, float k) {
  if (k < 0) k = 0;
  if (k > 1) k = 1;
  return {(uint8_t)(c.r * k + 0.5f), (uint8_t)(c.g * k + 0.5f), (uint8_t)(c.b * k + 0.5f)};
}
// From a to b as part goes from 0 to 1.
inline RGB mix(RGB a, RGB b, float part) {
  return {(uint8_t)(a.r + (b.r - a.r) * part + 0.5f), (uint8_t)(a.g + (b.g - a.g) * part + 0.5f), (uint8_t)(a.b + (b.b - a.b) * part + 0.5f)};
}
inline RGB hsv(float h, float s, float v) {
  h = h - floorf(h);
  float f = h * 6;
  int i = (int)f;
  f -= i;
  float p = v * (1 - s), q = v * (1 - s * f), t = v * (1 - s * (1 - f));
  float r, g, b;
  switch (i % 6) {
    case 0: r = v; g = t; b = p; break;
    case 1: r = q; g = v; b = p; break;
    case 2: r = p; g = v; b = t; break;
    case 3: r = p; g = q; b = v; break;
    case 4: r = t; g = p; b = v; break;
    default: r = v; g = p; b = q; break;
  }
  return {(uint8_t)(r * 255), (uint8_t)(g * 255), (uint8_t)(b * 255)};
}

}  // namespace ring
