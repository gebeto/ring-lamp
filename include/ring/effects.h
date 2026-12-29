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

  // Lava lamp: blobs of wax that rise, linger and sink. y is in rows above the bottom.
  static const int BLOBS = 5;
  struct Blob { float x = 0, y = 0, radius = 2, speed = 0, pace = 0.5f, drift = 0, heading = 1, pause = 0; };
  Blob blobs[BLOBS];
  bool lavaLit = false;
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
  void moveLava(float dt) {
    for (int i = 0; i < BLOBS; i++) {
      Blob& b = blobs[i];
      if (!lavaLit) {
        b.x = (i + random()) * W / BLOBS;
        b.y = random() * (H - 1);
        b.radius = 1.3f + 0.9f * random();
        b.heading = random() < 0.5f ? -1 : 1;
        b.pace = 0.3f + 0.5f * random();
        b.drift = (random() - 0.5f) * 0.6f;
      }
      float want = b.heading * b.pace;  // rows a second
      if (b.pause > 0) {
        want = 0;
        b.pause -= dt;
        if (b.pause <= 0) {  // set off the other way, at a new pace
          b.heading = -b.heading;
          b.pace = 0.3f + 0.5f * random();
          b.drift = (random() - 0.5f) * 0.6f;
        }
      } else if ((b.heading > 0 && b.y >= H - 1.5f) || (b.heading < 0 && b.y <= 0.3f)) {
        b.pause = (b.heading > 0 ? 2 : 1) + 2 * random();  // lingers longer at the top
      }
      b.speed += (want - b.speed) * fminf(1, 1.2f * dt);
      b.y += b.speed * dt;
      if (b.y < -1.5f) b.y = -1.5f;
      if (b.y > H + 0.5f) b.y = H + 0.5f;
      b.x = wrap(b.x + b.drift * dt);
    }
    lavaLit = true;
  }
  static float smooth(float a, float b, float v) {
    v = (v - a) / (b - a);
    v = v < 0 ? 0 : v > 1 ? 1 : v;
    return v * v * (3 - 2 * v);
  }
  void lava(Canvas& c, uint32_t ms) {
    float dt = (ms - last) / 1000.0f;
    if (dt > 0.1f) dt = 0.1f;  // after a pause, carry on instead of jumping
    last = ms;
    moveLava(dt);

    const RGB liquid = hex(0x200410), warmLiquid = hex(0x3a0a0c);
    const RGB edge = hex(0xa01000), body = hex(0xff4a00), core = hex(0xffa020);
    for (int y = 0; y < H; y++) {
      float up = H - 1 - y;
      RGB back = mix(liquid, warmLiquid, smooth(2.5f, 0, up));  // the heater glows at the base
      for (int x = 0; x < W; x++) {
        float field = 0;  // metaballs: blobs that come close melt into one
        for (int i = 0; i < BLOBS; i++) {
          const Blob& b = blobs[i];
          float dx = fabsf(x - b.x);
          if (dx > W / 2) dx = W - dx;  // the short way round, so there is no seam
          float dy = (up - b.y) * 1.3f;  // taller than wide, like wax
          field += b.radius * b.radius / (dx * dx + dy * dy + 0.05f);
        }
        float heat = smooth(1, 3, field);
        RGB wax = heat < 0.5f ? mix(edge, body, heat * 2) : mix(body, core, heat * 2 - 1);
        c.set(x, y, mix(back, wax, smooth(0.7f, 1.3f, field)));
      }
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
