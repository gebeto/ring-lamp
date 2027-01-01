// The ring as a lamp: fires, rainbow, plasma, lava lamp, aurora, police light, rising or bouncing rings, warm white or a chosen color.
// An effect slides up into place when it arrives and down out of the bottom when it leaves. Switching from one effect
// to another does both at once, so the lamp keeps two effects: the current one and the one leaving.
#include "modes.h"
#include "ring/effects.h"
#include "settings.h"

namespace {
const float SLIDE_MS = 500;
static_assert(ring::BOUNCE_STYLE.most == ring::RINGS_STYLE.most, "both ring effects share one line count clamp");

class Lamp : public Mode {
  struct State {
    ring::Effect effect = ring::FIRE;  // campfire until a request picks another effect: the lamp starts on it
    ring::RGB color = ring::hex(0xff8a2a);
    int lines = 1;  // of the rising or bouncing rings
    ring::Effects effects;
    float level = 0, target = 0;  // 0 = slid out of the bottom, 1 = in place
  };
  State states[2];
  int cur = 0;  // the other one is the effect leaving
  ring::Canvas leaving;
  uint32_t last = 0;

  // Draws one effect, slid down by how far it still has to go, and merges it into the picture.
  void drawState(State& s, ring::Canvas& into, bool merge, uint32_t now) {
    if (s.level <= 0) return;
    ring::Canvas& c = merge ? leaving : into;
    if (merge) c.clear();
    s.effects.intensity = cfg.fire / 100.0f;
    s.effects.draw(c, s.effect, s.color, now, s.lines);
    ring::slide(c, (1 - s.level) * ring::H);
    if (merge) ring::merge(into, c);
  }
  static void ramp(State& s, float step) {
    if (s.target > s.level) s.level = s.level + step < s.target ? s.level + step : s.target;
    else s.level = s.level - step > s.target ? s.level - step : s.target;
  }

 public:
  const char* route() const override { return "/api/lamp"; }
  bool configure(const Args& args) override {
    String e = args.get("effect");
    ring::Effect effect = e == "fire" ? ring::FIRE : e == "calm" ? ring::CALM : e == "blaze" ? ring::BLAZE : e == "rainbow" ? ring::RAINBOW : e == "plasma" ? ring::PLASMA : e == "lava" ? ring::LAVA : e == "aurora" ? ring::AURORA : e == "police" ? ring::POLICE : e == "rings" ? ring::RINGS : e == "bounce" ? ring::BOUNCE : e == "solid" ? ring::SOLID : ring::WARM;
    ring::RGB color = parseColor(args.get("color"), ring::hex(0xff8a2a));
    long lines = args.get("lines").toInt();  // 0 when missing or not a number
    if (lines < 1) lines = 1;
    if (lines > ring::RINGS_STYLE.most) lines = ring::RINGS_STYLE.most;
    State& s = states[cur];
    bool sameColor = s.color.r == color.r && s.color.g == color.g && s.color.b == color.b;
    bool same = s.effect == effect && (effect == ring::SOLID ? sameColor : effect == ring::RINGS || effect == ring::BOUNCE ? sameColor && s.lines == lines : true);
    bool onRing = s.level > 0 || s.target > 0;
    if (onRing && same) return true;  // nothing to change: it keeps burning
    if (onRing) {  // the effect on the ring leaves, and the new one arrives
      states[cur].target = 0;
      cur ^= 1;
      State& n = states[cur];
      uint32_t seed = n.effects.seed ^ millis();
      n.effects = ring::Effects();  // starts afresh, not where it was the last time it was shown
      n.effects.seed = seed ? seed : 1;
      n.level = 0;
      n.target = 1;
    }
    states[cur].effect = effect;
    states[cur].color = color;
    states[cur].lines = (int)lines;
    return true;
  }
  void enter(uint32_t now, Entry how) override {
    if (how == FRESH) {
      states[cur].level = 0;
      states[cur ^ 1].level = states[cur ^ 1].target = 0;
    }
    states[cur].target = 1;
  }
  void leave(uint32_t now) override { states[0].target = states[1].target = 0; }
  void draw(Frame& f) override {
    uint32_t dt = last ? f.now - last : 0;
    last = f.now;
    float step = (dt > 100 ? 100 : dt) / SLIDE_MS;
    ramp(states[0], step);
    ramp(states[1], step);
    drawState(states[cur], f.canvas, false, f.now);
    drawState(states[cur ^ 1], f.canvas, true, f.now);
  }
  String describe() const override { return "Lamp on"; }
  Leave leaveStyle() const override { return CUSTOM; }
  bool gone(float) const override { return states[0].level <= 0 && states[1].level <= 0; }
};
}  // namespace

Mode& modes::lamp() {
  static Lamp l;
  return l;
}
