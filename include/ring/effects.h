// Lamp effects: fires, rainbow, plasma, lava lamp and plain colors.
#pragma once
#include <math.h>
#include <stdint.h>

#include "canvas.h"
#include "color.h"

namespace ring {

enum Effect { FIRE = 0, RAINBOW = 1, PLASMA = 2, WARM = 3, SOLID = 4, CALM = 5, BLAZE = 6, LAVA = 7 };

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
inline constexpr FireStyle CAMPFIRE_STYLE = {1.3f, 1.5f, 5.5f, 2.5f, 0.12f, 1.6f, 0.35f, 0.12f, 7, 1.2f};
inline constexpr FireStyle CALM_STYLE = {1.2f, 1.2f, 3.6f, 1.0f, 0.05f, 0.6f, 0.14f, 0.04f, 3, 0.08f};
inline constexpr FireStyle BLAZE_STYLE = {2.2f, 3.5f, 8.0f, 3.0f, 0.25f, 3.0f, 0.55f, 0.25f, 14, 4.0f};

// How the lava lamp behaves. Heights are in rows above the bottom row, speeds in rows a second, times in seconds.
struct LavaStyle {
  float riseLow, riseHigh;      // range of the top rising speed
  float sinkShare;              // sinking speed as a share of the rising speed
  float restLow, restHigh;      // wait in the pool before growing again
  float lingerLow, lingerHigh;  // wait at the top before sinking
  float radiusLow, radiusHigh;
  float grow, melt;             // time to grow out of the pool, and to melt back in
  float drift;                  // strongest sideways drift, in columns a second
  float pool, ripple;           // height of the pool's surface, and how far it rises and dips
  float ceiling;                // highest a blob's middle goes
};
inline constexpr LavaStyle LAVA_STYLE = {2.0f, 3.0f, 0.6f, 0.5f, 3.0f, 1.0f, 3.0f, 1.5f, 2.1f, 1.0f, 1.2f, 0.3f, 0.0f, 0.75f, H - 1.6f};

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

  // Lava lamp: wax grows out of a pool on the bottom, rises, lingers at the top, cools, sinks and melts back in.
  // y is in rows above the bottom row. size is the radius now, radius the one it grows to.
  enum Phase : uint8_t { REST, GROW, RISE, TOP, SINK, MELT };
  static const int BLOBS = 5;
  struct Blob {
    Phase phase = REST;
    float x = 0, y = 0, size = 0, radius = 1.5f, speed = 0, top = 2, drift = 0, wait = 0;
    float temp = 1;         // 1 fresh from the pool, 0 fully cooled
    float sx = 1, sy = 1;   // shape: below 1 stretches the blob along that axis, above 1 squashes it
  };
  Blob blobs[BLOBS];
  bool lavaLit = false;
  float lavaClock = 0;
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
  // A column away from the wax already in the lamp, the best of a few tries, so blobs don't clump into a wall.
  float freeColumn() {
    float best = 0, room = -1;
    for (int k = 0; k < 4; k++) {
      float x = random() * W, near = W;
      for (int i = 0; i < BLOBS; i++) {
        if (blobs[i].phase == REST) continue;
        float d = fabsf(x - blobs[i].x);
        if (d > W / 2) d = W - d;
        if (d < near) near = d;
      }
      if (near > room) { room = near; best = x; }
    }
    return best;
  }
  void moveLava(const LavaStyle& s, float dt) {
    for (int i = 0; i < BLOBS; i++) {
      Blob& b = blobs[i];
      if (!lavaLit) { b.phase = REST; b.wait = 0.3f + i * 0.9f + random(); }  // staggered, so they don't move together
      float want = 0, sx = 1, sy = 1;
      switch (b.phase) {
        case REST:
          b.wait -= dt;
          if (b.wait <= 0) {
            b.phase = GROW;
            b.x = freeColumn();
            b.radius = s.radiusLow + (s.radiusHigh - s.radiusLow) * random();
            b.top = s.riseLow + (s.riseHigh - s.riseLow) * random();
            b.drift = (random() - 0.5f) * 2 * s.drift;
            b.size = 0;
            b.speed = 0;
            b.temp = 1;
          }
          break;
        case GROW:  // a bulge that swells out of the pool
          b.size += b.radius / s.grow * dt;
          if (b.size >= b.radius) { b.size = b.radius; b.phase = RISE; }
          b.y = s.pool - 0.8f + 1.1f * b.size / b.radius;
          b.temp = 1;
          break;
        case RISE:  // speeds up off the pool, slows near the top
          want = fmaxf(0.3f, b.top * fminf(1, (s.ceiling - b.y) / 1.5f));
          b.temp -= 0.08f * dt;
          if (b.y >= s.ceiling - 0.05f) { b.phase = TOP; b.wait = s.lingerLow + (s.lingerHigh - s.lingerLow) * random(); }
          break;
        case TOP:  // lingers, spreads and cools
          sx = 0.7f; sy = 1.5f;
          b.temp -= 0.35f * dt;
          b.wait -= dt;
          if (b.wait <= 0) b.phase = SINK;
          break;
        case SINK:  // slower than it rose, and settles gently onto the pool
          want = -fmaxf(0.25f, b.top * s.sinkShare * fminf(1, (b.y - s.pool) / 1.5f));
          b.temp -= 0.1f * dt;
          if (b.y <= s.pool + 0.4f) b.phase = MELT;
          break;
        case MELT:  // sinks into the pool and heats up again
          b.size -= b.radius / s.melt * dt;
          b.y -= 0.6f * dt;
          b.temp += dt;
          if (b.size <= 0) { b.size = 0; b.phase = REST; b.wait = s.restLow + (s.restHigh - s.restLow) * random(); }
          break;
      }
      if (b.phase == RISE || b.phase == SINK || b.phase == TOP) {
        b.speed += (want - b.speed) * fminf(1, 1.5f * dt);
        b.y += b.speed * dt;
        if (b.y > s.ceiling) b.y = s.ceiling;
      }
      if (b.phase == RISE) { float k = 1 + 0.3f * fabsf(b.speed); sy = 1 / (k * k); }  // stretched tall by its own speed
      b.sx += (sx - b.sx) * fminf(1, 2 * dt);
      b.sy += (sy - b.sy) * fminf(1, 2 * dt);
      b.temp = b.temp < 0 ? 0 : b.temp > 1 ? 1 : b.temp;
      if (b.phase != REST) b.x = wrap(b.x + b.drift * dt);
    }
    lavaLit = true;
  }
  // The lava is drawn in whole numbers: the board has no floating-point hardware, and floats per pixel cost too much.
  // Field values are in 1/4096ths (ONE is 1.0), temperatures, coverage and heat in 1/256ths.
  static const int32_t ONE = 4096;
  static const uint8_t LAVA_FLOOR = 12;  // dimmest wax that is drawn; red is always its brightest channel
  // 0 below lo, 256 above hi, and an S-curve between.
  static int32_t smoothstep(int32_t lo, int32_t hi, int32_t v) {
    if (v <= lo) return 0;
    if (v >= hi) return 256;
    int32_t t = (v - lo) * 256 / (hi - lo);
    return t * t * (768 - 2 * t) >> 16;
  }
  // Wax color by heat (0 to 256), from cooled deep red to the hot yellow-orange core. Never white.
  static RGB waxColor(int32_t heat) {
    static const RGB stops[4] = {{0x70, 0x08, 0x00}, {0xb8, 0x16, 0x00}, {0xff, 0x4a, 0x00}, {0xff, 0xa0, 0x20}};
    int32_t f = heat * 3;
    int i = f >= 768 ? 2 : f >> 8;
    int32_t part = f - (i << 8);
    const RGB &a = stops[i], &b = stops[i + 1];
    return {(uint8_t)(a.r + ((b.r - a.r) * part >> 8)), (uint8_t)(a.g + ((b.g - a.g) * part >> 8)), (uint8_t)(a.b + ((b.b - a.b) * part >> 8))};
  }
  void lava(Canvas& c, uint32_t ms) {
    const LavaStyle& s = LAVA_STYLE;
    float dt = (ms - last) / 1000.0f;
    if (dt > 0.1f) dt = 0.1f;  // after a pause, carry on instead of jumping
    last = ms;
    moveLava(s, dt);
    lavaClock += dt;

    // The pool: its surface rises and dips in whole waves round the ring, so there is no seam.
    // Below the surface it is solid wax, above it it fades out over 0.6 rows.
    // The waves round the ring are looked up, and moved along by the sum-of-angles rule, so there are only four sines a frame.
    static float wave2[W][2], wave3[W][2];
    static bool waves = false;
    if (!waves) {
      for (int x = 0; x < W; x++) {
        float a = x * 6.2831853f / W;
        wave2[x][0] = sinf(2 * a); wave2[x][1] = cosf(2 * a);
        wave3[x][0] = sinf(3 * a); wave3[x][1] = cosf(3 * a);
      }
      waves = true;
    }
    float p2 = 0.45f * lavaClock, p3 = 1 - 0.3f * lavaClock;
    float s2 = 0.6f * s.ripple * sinf(p2), c2 = 0.6f * s.ripple * cosf(p2);
    float s3 = 0.4f * s.ripple * sinf(p3), c3 = 0.4f * s.ripple * cosf(p3);
    const int32_t FADE = ONE * 6 / 10;  // 0.6 rows
    int32_t pool[H][W] = {};
    for (int x = 0; x < W; x++) {
      float surface = s.pool + wave2[x][0] * c2 + wave2[x][1] * s2 + wave3[x][0] * c3 + wave3[x][1] * s3;
      int32_t top = (int32_t)(surface * ONE);
      for (int up = 0; up < H; up++) {
        int32_t d = up * ONE - top;
        if (d >= FADE) break;
        int32_t rest = d <= 0 ? ONE : ONE - (d * d / FADE) * ONE / FADE;
        pool[H - 1 - up][x] = (rest * rest >> 12) - d;
      }
    }
    // Each blob's part of the field is (1 - q)^2, where q is its scaled distance squared over twice its size, squared.
    // It is 1 in the middle, about 0.56 at its size, and nothing from twice its size on, so wax ends cleanly.
    // q is worked out once a frame for every column and row.
    int32_t colQ[BLOBS][W], rowQ[BLOBS][H], temp[BLOBS];
    bool on[BLOBS];
    for (int i = 0; i < BLOBS; i++) {
      const Blob& b = blobs[i];
      on[i] = b.size > 0.05f;
      if (!on[i]) continue;
      temp[i] = (int32_t)(b.temp * 256);
      float k = ONE / (4 * b.size * b.size);
      for (int x = 0; x < W; x++) colQ[i][x] = ONE;
      int reach = (int)(2 * b.size / sqrtf(b.sx)) + 1;  // columns past this are out of the blob's reach
      if (reach > W / 2) reach = W / 2;
      int middle = (int)b.x;
      for (int n = -reach; n <= reach + 1; n++) {
        float dx = middle + n - b.x;  // the short way round, as n runs both ways
        float q = dx * dx * b.sx * k;
        int x = (middle + n + W) % W;
        colQ[i][x] = q >= ONE ? ONE : (int32_t)q;
      }
      for (int y = 0; y < H; y++) {
        float dy = (H - 1 - y) - b.y;
        float q = dy * dy * b.sy * k;
        rowQ[i][y] = q >= ONE ? ONE : (int32_t)q;
      }
    }
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) {
        int32_t field = pool[y][x], warm = field * 256;  // metaballs: wax that comes close melts into one. The pool is always hot
        for (int i = 0; i < BLOBS; i++) {
          if (!on[i]) continue;
          int32_t q = colQ[i][x] + rowQ[i][y];
          if (q >= ONE) continue;
          int32_t f = (ONE - q) * (ONE - q) >> 12;
          field += f;
          warm += f * temp[i];
        }
        int32_t cover = smoothstep(ONE * 35 / 100, ONE * 75 / 100, field);
        if (cover == 0) { c.set(x, y, {0, 0, 0}); continue; }  // only wax glows
        int32_t t = warm / field;
        RGB wax = waxColor((3 * t + smoothstep(ONE * 9 / 10, ONE * 18 / 10, field)) >> 2);  // thick wax is hotter at its core
        int32_t bright = cover * (166 + (90 * t >> 8)) >> 8;  // cooled wax is dimmer
        wax = {(uint8_t)(wax.r * bright >> 8), (uint8_t)(wax.g * bright >> 8), (uint8_t)(wax.b * bright >> 8)};
        if (wax.r < LAVA_FLOOR) wax = {0, 0, 0};  // edges go out instead of hovering faintly, where the LEDs step and flicker
        c.set(x, y, wax);
      }
  }
  void draw(Canvas& c, Effect e, RGB color, uint32_t ms) {
    float t = ms / 1000.0f;
    if (e == FIRE) { fire(c, CAMPFIRE_STYLE, ms); return; }
    if (e == CALM) { fire(c, CALM_STYLE, ms); return; }
    if (e == BLAZE) { fire(c, BLAZE_STYLE, ms); return; }
    if (e == LAVA) { lava(c, ms); return; }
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

}  // namespace ring
