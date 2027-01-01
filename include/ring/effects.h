// Lamp effects: fires, rainbow, plasma, lava lamp, aurora, police light, rising rings, bouncing rings and plain colors.
#pragma once
#include <math.h>
#include <stdint.h>

#include "canvas.h"
#include "color.h"

namespace ring {

enum Effect { FIRE = 0, RAINBOW = 1, PLASMA = 2, WARM = 3, SOLID = 4, CALM = 5, BLAZE = 6, LAVA = 7, AURORA = 8, POLICE = 9, RINGS = 10, BOUNCE = 11 };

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

// How the aurora behaves. Heights are in rows above the bottom row, widths in columns, times in seconds.
struct AuroraStyle {
  float edge, ripple;          // a curtain's bright lower edge, and how far it rises and dips along the curtain
  float reachLow, reachHigh;   // how far a curtain reaches above its edge before it fades out
  float sway;                  // how much the reach rises and dips along a curtain
  float widthLow, widthHigh;   // a curtain's half-width; never more than 0.45 of the width, so there is dark sky
  float strengthLow;           // the dimmest a curtain gets; the brightest is 1
  float driftLow, driftHigh;   // how fast a curtain drifts round, in columns a second
  float change;                // average wait before a curtain picks a new width, strength and drift
  float follow;                // how fast it eases toward them, a second
  float rays, raySpeed;        // how much the rays dim between them, and how fast they move, in radians a second
};
inline constexpr AuroraStyle AURORA_STYLE = {1.2f, 0.45f, 4.0f, 8.5f, 0.8f, 2.5f, 5.5f, 0.45f, 0.15f, 0.5f, 6.0f, 0.35f, 0.55f, 1.3f};

// How the police light behaves. Times are in seconds, from the start of each repeat of the strobe pattern.
struct PoliceStyle {
  float turns;   // how fast the halves spin, in turns a second
  float period;  // the strobe pattern repeats this often
  float flash;   // how long each flash stays on
  float again;   // from the start of a flash to the start of the second flash of the pair
  float blueAt;  // when blue's pair starts; red's starts at 0, and the rest of the period is dark
  float glow;    // the row under the bar, as a share of the bar's brightness
};
inline constexpr PoliceStyle POLICE_STYLE = {1.5f, 0.6f, 0.06f, 0.12f, 0.24f, 0.15f};

// How the rising rings behave.
struct RingsStyle {
  int speed;  // in rows a second
  int most;     // the most lines at once; on 8 rows, 4 still leaves a dark row between two lines
};
inline constexpr RingsStyle RINGS_STYLE = {(H - 1) * 2, 4};  // bottom row to top row in 0.5 s

// How the bouncing rings behave.
struct BounceStyle {
  int period;  // one full bounce, bottom row to top row and back, in ms
  int most;    // the most lines at once
};
inline constexpr BounceStyle BOUNCE_STYLE = {1000, 4};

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

  // Aurora: soft curtains of light on a dark sky, bright along a wavy lower edge, fading through teal to violet above.
  // They drift round the ring and ease toward new widths, strengths, heights and drifts now and then, so the picture never loops.
  static const int CURTAINS = W >= 24 ? 3 : W >= 12 ? 2 : 1;
  struct Curtain {
    float x = 0, width = 3, strength = 1, drift = 0, reach = 4, wait = 0;
    float wantWidth = 3, wantStrength = 1, wantDrift = 0, wantReach = 4;  // what it eases toward
  };
  Curtain curtains[CURTAINS];
  bool auroraLit = false;
  float auroraClock = 0;

  // Police light: a red and a blue half on the top two rows, spinning round and strobing in double flashes.
  // The picture is worked out from this clock alone.
  float policeClock = 0;

  // Rising rings: full-width lines of one color, spaced evenly, rising from the bottom row and coming back in at it.
  // The lead line's height above the bottom row, in thousandths of a row, kept in [0, H * 1000) so it never grows.
  uint32_t ringsLift = 0;
  // Bouncing rings: the same lines, bouncing between the bottom and top rows with sine easing, spread evenly through one bounce.
  // Where the lead line is in its bounce, in ticks of 1/12 ms, kept in [0, period * 12) so it never grows.
  uint32_t bouncePhase = 0;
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
  void aimCurtain(Curtain& k, const AuroraStyle& s) {
    float most = fminf(s.widthHigh, W * 0.45f), least = fminf(s.widthLow, most);
    k.wantWidth = least + (most - least) * random();
    k.wantStrength = s.strengthLow + (1 - s.strengthLow) * random();
    k.wantDrift = (s.driftLow + (s.driftHigh - s.driftLow) * random()) * (random() < 0.5f ? -1 : 1);
    k.wantReach = s.reachLow + (s.reachHigh - s.reachLow) * random();
    k.wait = s.change * (0.6f + 0.8f * random());
  }
  void moveAurora(const AuroraStyle& s, float dt) {
    float ease = fminf(1, s.follow * dt);
    for (int i = 0; i < CURTAINS; i++) {
      Curtain& k = curtains[i];
      if (!auroraLit) {  // fully formed from the first frame, spread round the ring
        aimCurtain(k, s);
        k.x = (i + 0.3f + 0.4f * random()) * W / CURTAINS;
        k.width = k.wantWidth;
        k.strength = k.wantStrength;
        k.drift = k.wantDrift;
        k.reach = k.wantReach;
        k.wait *= random();  // staggered, so they don't change together
      }
      k.wait -= dt;
      if (k.wait <= 0) aimCurtain(k, s);
      k.width += (k.wantWidth - k.width) * ease;
      k.strength += (k.wantStrength - k.strength) * ease;
      k.drift += (k.wantDrift - k.drift) * ease;  // turning round passes smoothly through standing still
      k.reach += (k.wantReach - k.reach) * ease;
      k.x = wrap(k.x + k.drift * dt);
    }
    auroraLit = true;
    auroraClock += dt;
  }
  // Aurora color by height in the curtain, 0 at the lower edge to 256 at the top: green, teal, violet. Never white.
  static RGB auroraColor(int32_t t) {
    static const RGB stops[3] = {{0x10, 0xff, 0x50}, {0x00, 0xd0, 0x90}, {0x80, 0x10, 0xff}};
    const int32_t SPLIT = 115;  // teal at 0.45
    bool low = t < SPLIT;
    const RGB &a = stops[low ? 0 : 1], &b = stops[low ? 1 : 2];
    int32_t part = low ? t * 256 / SPLIT : (t - SPLIT) * 256 / (256 - SPLIT);
    return {(uint8_t)(a.r + ((b.r - a.r) * part >> 8)), (uint8_t)(a.g + ((b.g - a.g) * part >> 8)), (uint8_t)(a.b + ((b.b - a.b) * part >> 8))};
  }
  static const uint8_t AURORA_FLOOR = 10;  // dimmest light that is drawn, in its brightest channel
  // Worked out once a frame for each column in floats, then for each pixel in whole numbers, as the lava is.
  void aurora(Canvas& c, uint32_t ms) {
    const AuroraStyle& s = AURORA_STYLE;
    float dt = (ms - last) / 1000.0f;
    if (dt > 0.1f) dt = 0.1f;  // after a pause, carry on instead of jumping
    last = ms;
    moveAurora(s, dt);

    // Every wave is a whole number of waves round the ring, so there is no seam. The sines of k times each column's
    // angle are looked up, and moved along by the sum-of-angles rule, so a frame costs only a few sines.
    static float ksin[8][W], kcos[8][W];
    static bool tables = false;
    if (!tables) {
      for (int k = 0; k < 8; k++)
        for (int x = 0; x < W; x++) {
          float a = k * x * 6.2831853f / W;
          ksin[k][x] = sinf(a);
          kcos[k][x] = cosf(a);
        }
      tables = true;
    }
    const bool wide = W >= 24;
    const int R1 = wide ? 2 : 1, R2 = R1 + 1, RAY1 = wide ? 5 : 2, RAY2 = wide ? 7 : 3;
    struct Wave { float s, c; };  // amp * sin(phase), amp * cos(phase): the wave at x is sin(k a + phase)
    auto wave = [](float amp, float phase) { return Wave{amp * sinf(phase), amp * cosf(phase)}; };
    float t = auroraClock;
    Wave e1 = wave(0.6f * s.ripple, 0.4f * t), e2 = wave(0.4f * s.ripple, 1 - 0.27f * t);
    Wave sway = wave(s.sway, 2 + 0.15f * t);
    Wave r1 = wave(1, s.raySpeed * t), r2 = wave(1, 3 - 0.7f * s.raySpeed * t);

    int32_t glow[W], edge[W], perRow[W];  // glow in 1/256ths, the edge in 1/256ths of a row, 65536 / reach
    for (int x = 0; x < W; x++) {
      float g = 0, weight = 0, reach = 0;  // a column shared by two curtains reaches as high as the one that covers it more
      for (int i = 0; i < CURTAINS; i++) {
        const Curtain& k = curtains[i];
        float d = fabsf(x - k.x);
        if (d > W / 2.0f) d = W - d;  // the short way round
        float u = d / k.width;
        if (u >= 1) continue;
        u = 1 - u * u;
        u *= u;
        g += k.strength * u;
        weight += u;
        reach += k.reach * u;
      }
      if (g > 1) g = 1;
      reach = weight > 0 ? reach / weight : s.reachLow;
      float rays = 1 - s.rays * (0.5f + 0.25f * (ksin[RAY1][x] * r1.c + kcos[RAY1][x] * r1.s + ksin[RAY2][x] * r2.c + kcos[RAY2][x] * r2.s));
      glow[x] = (int32_t)(g * rays * 256);
      float e = s.edge + ksin[R1][x] * e1.c + kcos[R1][x] * e1.s + ksin[R2][x] * e2.c + kcos[R2][x] * e2.s;
      edge[x] = (int32_t)(e * 256);
      perRow[x] = (int32_t)(65536 / fmaxf(1, reach + ksin[R1][x] * sway.c + kcos[R1][x] * sway.s));
    }
    const int32_t BELOW = 180;  // the light goes out within 0.7 rows below the edge
    for (int y = 0; y < H; y++)
      for (int x = 0; x < W; x++) {
        int32_t d = (H - 1 - y) * 256 - edge[x], ramp, up;
        if (glow[x] <= 0 || d <= -BELOW) { c.set(x, y, {0, 0, 0}); continue; }
        if (d < 0) {
          int32_t k = (BELOW + d) * 256 / BELOW;
          ramp = k * k >> 8;
          up = 0;
        } else {
          up = d * perRow[x] >> 16;  // 0 at the edge, 256 at the curtain's top
          if (up >= 256) { c.set(x, y, {0, 0, 0}); continue; }
          int32_t r = 256 - up;
          ramp = r * (102 + (154 * r >> 8)) >> 8;  // brightest at the edge, falling off fast, then slowly
        }
        int32_t bright = glow[x] * ramp >> 8;
        RGB p = auroraColor(up);
        p = {(uint8_t)(p.r * bright >> 8), (uint8_t)(p.g * bright >> 8), (uint8_t)(p.b * bright >> 8)};
        uint8_t top = p.r > p.g ? p.r : p.g;
        if (p.b > top) top = p.b;
        if (top < AURORA_FLOOR) p = {0, 0, 0};  // edges go out instead of hovering faintly, where the LEDs step and flicker
        c.set(x, y, p);
      }
  }
  // A flash pair that starts at 0: on, off, on again, off.
  static bool flashing(const PoliceStyle& s, float t) {
    return t >= 0 && (t < s.flash || (t >= s.again && t < s.again + s.flash));
  }
  void police(Canvas& c, uint32_t ms) {
    const PoliceStyle& s = POLICE_STYLE;
    float dt = (ms - last) / 1000.0f;
    if (dt > 0.1f) dt = 0.1f;  // after a pause, carry on instead of jumping
    last = ms;
    policeClock += dt;

    float spin = policeClock * s.turns;
    float b = (spin - floorf(spin)) * W;  // the border where blue starts; blue runs W/2 columns on from it
    float step = fmodf(policeClock, s.period);
    bool redOn = flashing(s, step), blueOn = flashing(s, step - s.blueAt);
    const float half = W / 2.0f;
    for (int x = 0; x < W; x++) {
      // How much of the column [x, x+1) lies in the blue arc, measured round the ring from the border.
      float d = wrap(x - b);
      float blue = fmaxf(0, fminf(d + 1, half) - d) + fmaxf(0, d + 1 - W);  // the second part is where the column wraps into the arc
      float red = 1 - blue;
      RGB bar = {(uint8_t)(redOn ? 255 * red + 0.5f : 0), 0, (uint8_t)(blueOn ? 255 * blue + 0.5f : 0)};
      for (int y = 0; y < H; y++) c.set(x, y, y < 2 ? bar : y == 2 ? scale(bar, s.glow) : RGB{0, 0, 0});
    }
  }
  void rings(Canvas& c, RGB color, int lines, uint32_t ms) {
    const RingsStyle& s = RINGS_STYLE;
    const uint32_t round = H * 1000;  // one trip round the display, in thousandths of a row
    uint32_t step = ms - last;
    if (step > 100) step = 100;  // after a pause, carry on instead of jumping
    last = ms;
    // Whole numbers, like scrolling text: ms times rows a second is thousandths of a row, so nothing rounds or builds up.
    ringsLift = (ringsLift + step * (uint32_t)s.speed) % round;
    if (lines < 1) lines = 1;
    if (lines > s.most) lines = s.most;

    // How much of the line each row gets, in 1/256ths. Rows count up from the bottom.
    uint32_t share[H] = {};
    for (int i = 0; i < lines; i++) {
      uint32_t p = (ringsLift + i * round / lines) % round;  // the line's height above the bottom row, in thousandths
      uint32_t low = p / 1000;
      uint32_t up = ((p % 1000) * 256 + 500) / 1000;
      share[low] += 256 - up;
      share[(low + 1) % H] += up;  // past the top row, it comes back in at the bottom
    }
    c.clear();
    for (int row = 0; row < H; row++) {
      uint32_t k = share[row] > 256 ? 256 : share[row];
      if (!k) continue;
      c.row(H - 1 - row, {(uint8_t)(color.r * k >> 8), (uint8_t)(color.g * k >> 8), (uint8_t)(color.b * k >> 8)});
    }
  }
  void bounce(Canvas& c, RGB color, int lines, uint32_t ms) {
    const BounceStyle& s = BOUNCE_STYLE;
    const uint32_t TICKS = 12;  // a tick a twelfth of a ms, so a bounce splits evenly into 1, 2, 3 or 4 lines
    const uint32_t period = (uint32_t)s.period * TICKS;
    uint32_t step = ms - last;
    if (step > 100) step = 100;  // after a pause, carry on instead of jumping
    last = ms;
    // Whole numbers, like scrolling text: the phase only ever wraps, so nothing rounds or builds up over days.
    bouncePhase = (bouncePhase + step * TICKS) % period;
    if (lines < 1) lines = 1;
    if (lines > s.most) lines = s.most;

    // How much of the line each row gets, in 1/256ths. Rows count up from the bottom.
    uint32_t share[H] = {};
    for (int i = 0; i < lines; i++) {
      uint32_t p = (bouncePhase + i * period / lines) % period;
      // The height is worked out afresh from the phase: 0 at the bottom row, H - 1 at the top, slowest at both ends.
      float up = (1 - cosf(p * 6.2831853f / period)) * 0.5f;
      uint32_t h = (uint32_t)(up * (H - 1) * 256 + 0.5f);  // in 1/256ths of a row
      if (h > (uint32_t)(H - 1) * 256) h = (H - 1) * 256;  // float can land a hair past the top row
      uint32_t low = h >> 8, frac = h & 255;
      share[low] += 256 - frac;
      if (frac) share[low + 1] += frac;  // never past the top row, so nothing comes back in at the bottom
    }
    c.clear();
    for (int row = 0; row < H; row++) {
      uint32_t k = share[row] > 256 ? 256 : share[row];  // crossing lines add up, but never past the full color
      if (!k) continue;
      c.row(H - 1 - row, {(uint8_t)(color.r * k >> 8), (uint8_t)(color.g * k >> 8), (uint8_t)(color.b * k >> 8)});
    }
  }
  void draw(Canvas& c, Effect e, RGB color, uint32_t ms, int lines = 1) {
    float t = ms / 1000.0f;
    if (e == FIRE) { fire(c, CAMPFIRE_STYLE, ms); return; }
    if (e == CALM) { fire(c, CALM_STYLE, ms); return; }
    if (e == BLAZE) { fire(c, BLAZE_STYLE, ms); return; }
    if (e == LAVA) { lava(c, ms); return; }
    if (e == AURORA) { aurora(c, ms); return; }
    if (e == POLICE) { police(c, ms); return; }
    if (e == RINGS) { rings(c, color, lines, ms); return; }
    if (e == BOUNCE) { bounce(c, color, lines, ms); return; }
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
