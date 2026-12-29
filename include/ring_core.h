// Drawing code for the ring: text, signs, timer and lamp effects.
// It has no hardware calls, so it can also be compiled and tested on a computer.
#pragma once
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

namespace ring {

const int W = 32;           // columns around the ring
const int H = 8;            // rows, 0 at the top
const int FRONT = 16;       // the front is the line between columns 15 and 16. The seam (31 to 0) is at the back
const int MAX_STRIP = 1200; // longest text, in columns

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

// 5x7 letters, ASCII 32 to 126, one byte per column, lowest bit at the top.
static const uint8_t FONT[95][5] = {
  {0x00,0x00,0x00,0x00,0x00},{0x00,0x00,0x5F,0x00,0x00},{0x00,0x07,0x00,0x07,0x00},{0x14,0x7F,0x14,0x7F,0x14},
  {0x24,0x2A,0x7F,0x2A,0x12},{0x23,0x13,0x08,0x64,0x62},{0x36,0x49,0x56,0x20,0x50},{0x00,0x00,0x07,0x00,0x00},
  {0x00,0x1C,0x22,0x41,0x00},{0x00,0x41,0x22,0x1C,0x00},{0x14,0x08,0x3E,0x08,0x14},{0x08,0x08,0x3E,0x08,0x08},
  {0x00,0x50,0x30,0x00,0x00},{0x08,0x08,0x08,0x08,0x08},{0x00,0x60,0x60,0x00,0x00},{0x20,0x10,0x08,0x04,0x02},
  {0x3E,0x41,0x41,0x41,0x3E},{0x00,0x42,0x7F,0x40,0x00},{0x42,0x61,0x51,0x49,0x46},{0x21,0x41,0x45,0x4B,0x31},
  {0x18,0x14,0x12,0x7F,0x10},{0x27,0x45,0x45,0x45,0x39},{0x3C,0x4A,0x49,0x49,0x30},{0x01,0x71,0x09,0x05,0x03},
  {0x36,0x49,0x49,0x49,0x36},{0x06,0x49,0x49,0x29,0x1E},{0x00,0x36,0x36,0x00,0x00},{0x00,0x56,0x36,0x00,0x00},
  {0x08,0x14,0x22,0x41,0x00},{0x14,0x14,0x14,0x14,0x14},{0x00,0x41,0x22,0x14,0x08},{0x02,0x01,0x51,0x09,0x06},
  {0x32,0x49,0x79,0x41,0x3E},{0x7E,0x11,0x11,0x11,0x7E},{0x7F,0x49,0x49,0x49,0x36},{0x3E,0x41,0x41,0x41,0x22},
  {0x7F,0x41,0x41,0x22,0x1C},{0x7F,0x49,0x49,0x49,0x41},{0x7F,0x09,0x09,0x09,0x01},{0x3E,0x41,0x49,0x49,0x7A},
  {0x7F,0x08,0x08,0x08,0x7F},{0x00,0x41,0x7F,0x41,0x00},{0x20,0x40,0x41,0x3F,0x01},{0x7F,0x08,0x14,0x22,0x41},
  {0x7F,0x40,0x40,0x40,0x40},{0x7F,0x02,0x0C,0x02,0x7F},{0x7F,0x04,0x08,0x10,0x7F},{0x3E,0x41,0x41,0x41,0x3E},
  {0x7F,0x09,0x09,0x09,0x06},{0x3E,0x41,0x51,0x21,0x5E},{0x7F,0x09,0x19,0x29,0x46},{0x46,0x49,0x49,0x49,0x31},
  {0x01,0x01,0x7F,0x01,0x01},{0x3F,0x40,0x40,0x40,0x3F},{0x1F,0x20,0x40,0x20,0x1F},{0x3F,0x40,0x38,0x40,0x3F},
  {0x63,0x14,0x08,0x14,0x63},{0x07,0x08,0x70,0x08,0x07},{0x61,0x51,0x49,0x45,0x43},{0x00,0x7F,0x41,0x41,0x00},
  {0x02,0x04,0x08,0x10,0x20},{0x00,0x41,0x41,0x7F,0x00},{0x04,0x02,0x01,0x02,0x04},{0x40,0x40,0x40,0x40,0x40},
  {0x00,0x01,0x02,0x04,0x00},{0x20,0x54,0x54,0x54,0x78},{0x7F,0x48,0x44,0x44,0x38},{0x38,0x44,0x44,0x44,0x20},
  {0x38,0x44,0x44,0x48,0x7F},{0x38,0x54,0x54,0x54,0x18},{0x08,0x7E,0x09,0x01,0x02},{0x0C,0x52,0x52,0x52,0x3E},
  {0x7F,0x08,0x04,0x04,0x78},{0x00,0x44,0x7D,0x40,0x00},{0x20,0x40,0x44,0x3D,0x00},{0x7F,0x10,0x28,0x44,0x00},
  {0x00,0x41,0x7F,0x40,0x00},{0x7C,0x04,0x18,0x04,0x78},{0x7C,0x08,0x04,0x04,0x78},{0x38,0x44,0x44,0x44,0x38},
  {0x7C,0x14,0x14,0x14,0x08},{0x08,0x14,0x14,0x18,0x7C},{0x7C,0x08,0x04,0x04,0x08},{0x48,0x54,0x54,0x54,0x20},
  {0x04,0x3F,0x44,0x40,0x20},{0x3C,0x40,0x40,0x20,0x7C},{0x1C,0x20,0x40,0x20,0x1C},{0x3C,0x40,0x30,0x40,0x3C},
  {0x44,0x28,0x10,0x28,0x44},{0x0C,0x50,0x50,0x50,0x3C},{0x44,0x64,0x54,0x4C,0x44},{0x00,0x08,0x36,0x41,0x00},
  {0x00,0x00,0x7F,0x00,0x00},{0x00,0x41,0x36,0x08,0x00},{0x08,0x04,0x08,0x10,0x08}};
static const uint8_t DEGREE[3] = {0x02, 0x05, 0x02};

// A line of text as columns, each with its own color.
struct Strip {
  uint8_t bits[MAX_STRIP];
  RGB color[MAX_STRIP];
  int n = 0;
  void clear() { n = 0; }
  void column(uint8_t b, RGB c) {
    if (n < MAX_STRIP) { bits[n] = b; color[n] = c; n++; }
  }
  void gap(int count) { while (count-- > 0) column(0, {0, 0, 0}); }
  // Adds text with one empty column between letters. UTF-8 is read, but only ASCII and the degree sign have letters.
  void text(const char* s, RGB c) {
    bool first = true;
    while (*s) {
      uint8_t ch = (uint8_t)*s++;
      const uint8_t* glyph;
      int from = 0, to = 4;
      if (ch >= 0x80) {
        uint8_t next = (uint8_t)*s;
        while (((uint8_t)*s & 0xC0) == 0x80) s++;
        if (ch == 0xC2 && next == 0xB0) { glyph = DEGREE; to = 2; }
        else glyph = FONT['?' - 32];
      } else if (ch < 32 || ch > 126) {
        glyph = FONT['?' - 32];
      } else {
        glyph = FONT[ch - 32];
      }
      if (glyph == FONT[0]) {
        to = 0;  // a space is one column, plus the gap on each side
      } else {
        while (from < to && !glyph[from]) from++;
        while (to > from && !glyph[to]) to--;
      }
      if (!first) gap(1);
      first = false;
      for (int i = from; i <= to; i++) column(glyph[i], c);
    }
  }
};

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

// How the panel's single data line runs. Corners are as seen from outside, with the lamp upright.
enum Corner { TOP_LEFT = 0, TOP_RIGHT = 1, BOTTOM_LEFT = 2, BOTTOM_RIGHT = 3 };
struct Layout {
  uint8_t corner = BOTTOM_RIGHT;
  bool zigzag = true;
  bool byRows = false;
  uint8_t turn = 0;  // moves the picture this many columns round
};
inline int pixelIndex(const Layout& l, int x, int y) {
  x = (x + l.turn) % W;
  if (l.corner == TOP_RIGHT || l.corner == BOTTOM_RIGHT) x = W - 1 - x;
  if (l.corner == BOTTOM_LEFT || l.corner == BOTTOM_RIGHT) y = H - 1 - y;
  if (l.byRows) return y * W + ((l.zigzag && (y & 1)) ? W - 1 - x : x);
  return x * H + ((l.zigzag && (x & 1)) ? H - 1 - y : y);
}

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

enum Effect { FIRE = 0, RAINBOW = 1, PLASMA = 2, WARM = 3, SOLID = 4, CALM = 5, BLAZE = 6 };

// How a fire behaves. Heights are in rows, rates are times a second.
struct FireStyle {
  float bed;       // glow that is always there, all the way round
  float low, high; // range of the flame heights
  float flare;     // added to a flame that flares up
  float flares;    // chance of a flare each time a flame changes
  float pace;      // how fast the flames change
  float flicker;
  float gusts, wind;  // how often, and the strongest, in columns a second
  float sparks;
};
const FireStyle CAMPFIRE_STYLE = {1.3f, 1.5f, 5.5f, 2.5f, 0.12f, 1.6f, 0.35f, 0.12f, 7, 1.2f};
const FireStyle CALM_STYLE = {1.2f, 1.2f, 3.6f, 1.0f, 0.05f, 0.6f, 0.14f, 0.04f, 3, 0.08f};
const FireStyle BLAZE_STYLE = {2.2f, 3.5f, 8.0f, 3.0f, 0.25f, 3.0f, 0.55f, 0.25f, 14, 4.0f};

struct Effects {
  static const int TONGUES = 6, SPARKS = 6;
  struct Tongue { float x = 0, width = 3, height = 0, target = 0, drift = 0, wait = 0; };
  struct Spark { float x = 0, up = 0, speed = 0, life = 0; };  // life runs from 1 to 0
  Tongue tongues[TONGUES];
  Spark sparks[SPARKS];
  float heat[H][W] = {};
  float intensity = 0.5f;  // of the fires, 0 to 1
  float wind = 0, windTarget = 0, gustLeft = 0;
  bool lit = false;
  uint32_t seed = 2463534242u;
  uint32_t last = 0;
  float random() {
    seed ^= seed << 13; seed ^= seed >> 17; seed ^= seed << 5;
    return (seed & 0xFFFFFF) / 16777216.0f;
  }
  static float wrap(float x) { return x - W * floorf(x / W); }
  static RGB fireColor(float t) {
    return {(uint8_t)(255 * fminf(1, t * 1.8f)), (uint8_t)(150 * t * t), (uint8_t)(24 * t * t * t * t)};
  }
  void moveFire(const FireStyle& s, float dt) {
    float size = 0.65f + 0.7f * intensity, often = 0.2f + 1.6f * intensity;
    float pace = s.pace * (0.6f + 0.8f * intensity);

    // Now and then a gust pushes everything round the ring.
    if (gustLeft > 0) {
      gustLeft -= dt;
      if (gustLeft <= 0) windTarget = 0;
    } else if (random() < s.gusts * often * dt) {
      gustLeft = 1 + 2 * random();
      windTarget = s.wind * (0.5f + 0.5f * random()) * (random() < 0.5f ? -1 : 1);
    }
    wind += (windTarget - wind) * fminf(1, 2 * dt);

    for (int i = 0; i < TONGUES; i++) {
      Tongue& f = tongues[i];
      if (!lit) f.x = (i + random()) * W / TONGUES;
      f.wait -= dt * pace;
      if (f.wait <= 0) {
        f.wait = 0.5f + random();
        f.target = s.low + (s.high - s.low) * random();
        if (random() < s.flares * often) { f.target += s.flare; f.wait = 0.5f; }
        f.target *= size;
        f.width = 2 + 2 * random();
        f.drift = (random() - 0.5f) * 1.5f * pace;
      }
      f.height += (f.target - f.height) * fminf(1, 3 * pace * dt);
      f.x = wrap(f.x + (f.drift + wind) * dt);
    }
    lit = true;

    bool launch = random() < s.sparks * often * dt;
    for (int i = 0; i < SPARKS; i++) {
      Spark& p = sparks[i];
      if (p.life > 0) {
        p.up += p.speed * dt;
        p.x = wrap(p.x + (wind * 1.5f + (random() - 0.5f) * 8) * dt);
        p.life -= dt * 1.1f;
        if (p.up >= H) p.life = 0;
      } else if (launch) {
        launch = false;
        const Tongue* tall = &tongues[0];  // the taller of two picked at random
        for (int k = 0; k < 2; k++) {
          const Tongue& f = tongues[(int)(random() * TONGUES)];
          if (!k || f.height > tall->height) tall = &f;
        }
        p.x = wrap(tall->x + (random() - 0.5f) * 2);
        p.up = fminf(tall->height, H - 2);
        p.speed = 5 + 5 * random();
        p.life = 1;
      }
    }
  }
  void fire(Canvas& c, const FireStyle& s, uint32_t ms) {
    float dt = (ms - last) / 1000.0f;
    if (dt > 0.1f) dt = 0.1f;  // after a pause, carry on instead of jumping
    last = ms;
    moveFire(s, dt);

    float top[W];  // height of the fire in each column
    for (int x = 0; x < W; x++) {
      top[x] = s.bed;
      for (int i = 0; i < TONGUES; i++) {
        float d = fabsf(x - tongues[i].x);
        if (d > W / 2) d = W - d;
        d /= tongues[i].width;
        if (d >= 1) continue;
        float h = tongues[i].height * (1 - d * d);
        if (h > top[x]) top[x] = h;
      }
    }
    float follow = fminf(1, 14 * dt), flicker = s.flicker * (0.6f + 0.8f * intensity);
    for (int y = 0; y < H; y++) {
      float up = H - 1 - y + 0.4f;
      float lean = wrap(-wind * 0.05f * up);  // the wind bends the tips more than the base
      int whole = (int)lean;
      float part = lean - whole;
      for (int x = 0; x < W; x++) {
        float h = top[(x + whole) % W] * (1 - part) + top[(x + whole + 1) % W] * part;
        float t = (h - up) * 0.27f;
        if (t > 0) t += flicker * (random() - 0.5f);
        t = t < 0 ? 0 : t > 1 ? 1 : t;
        heat[y][x] += (t - heat[y][x]) * follow;
        c.set(x, y, fireColor(heat[y][x]));
      }
    }
    for (int i = 0; i < SPARKS; i++) {
      const Spark& p = sparks[i];
      if (p.life <= 0) continue;
      // Shared between the four pixels around it, so that it glides.
      int left = (int)p.x, low = (int)p.up;
      float right = p.x - left, high = p.up - low;
      for (int n = 0; n < 4; n++) {
        int x = (left + (n & 1)) % W, y = H - 1 - low - (n >> 1);
        if (y < 0) continue;
        RGB glow = scale(hex(0xffa028), p.life * (n & 1 ? right : 1 - right) * (n >> 1 ? high : 1 - high));
        RGB& to = c.px[y][x];
        if (glow.r > to.r) to.r = glow.r;
        if (glow.g > to.g) to.g = glow.g;
        if (glow.b > to.b) to.b = glow.b;
      }
    }
  }
  void draw(Canvas& c, Effect e, RGB color, uint32_t ms) {
    float t = ms / 1000.0f;
    if (e == FIRE) { fire(c, CAMPFIRE_STYLE, ms); return; }
    if (e == CALM) { fire(c, CALM_STYLE, ms); return; }
    if (e == BLAZE) { fire(c, BLAZE_STYLE, ms); return; }
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) {
        float a = x * 6.2831853f / W;  // whole waves round the ring, so there is no seam
        if (e == RAINBOW) c.set(x, y, hsv(x / (float)W + y * 0.02f + t / 14, 1, 1));
        else if (e == PLASMA) {
          float v = sinf(a * 2 + t * 0.7f) + sinf(y * 0.7f - t * 0.9f) + sinf(a + y * 0.45f + t * 0.5f);
          c.set(x, y, hsv(0.62f + v * 0.11f, 0.9f, 0.6f + 0.13f * v));
        } else if (e == WARM) c.set(x, y, hex(0xff8a2a));
        else c.set(x, y, color);
      }
  }
};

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

inline const char* weatherWord(int code) {
  if (code == 0 || code == 1) return "CLEAR";
  if (code == 2 || code == 3) return "CLOUDY";
  if (code == 45 || code == 48) return "FOG";
  if (code >= 51 && code <= 57) return "DRIZZLE";
  if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82)) return "RAIN";
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) return "SNOW";
  if (code >= 95 && code <= 99) return "STORM";
  return "";
}
inline RGB weatherColor(int code) {
  const char* w = weatherWord(code);
  if (!strcmp(w, "CLEAR")) return hex(0xffb400);
  if (!strcmp(w, "RAIN") || !strcmp(w, "DRIZZLE")) return hex(0x2a6cff);
  if (!strcmp(w, "SNOW")) return hex(0x9ad0ff);
  if (!strcmp(w, "STORM")) return hex(0xa040ff);
  return hex(0x8aa0b0);
}

// Finds "key":number after `from` in a small JSON reply.
inline bool jsonNumber(const char* json, const char* from, const char* key, double* out) {
  const char* p = from ? strstr(json, from) : json;
  if (!p) return false;
  if (from) p += strlen(from);
  char quoted[48];
  snprintf(quoted, sizeof quoted, "\"%s\":", key);
  p = strstr(p, quoted);
  if (!p) return false;
  return sscanf(p + strlen(quoted), " %lf", out) == 1;
}

}  // namespace ring
