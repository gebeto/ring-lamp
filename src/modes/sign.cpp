// A word or short message, scrolling, steady or pulsing, with a line above it.
// Scrolling text arrives at the seam and runs out at it, and its line fades. Still text slides up and down with its
// line. A new sign over a sign does both at once, so the sign keeps two: the current one and the one leaving.
#include "modes.h"
#include "ring/text.h"
#include "settings.h"

namespace {
const float SLIDE_MS = 500, FADE_MS = 400;

class Sign : public Mode {
  struct State {
    String text;
    ring::RGB color = {255, 0, 0};
    ring::Fx fx = ring::FX_SCROLL;
    ring::Strip strip;
    uint32_t start = 0;           // when it started to arrive
    float level = 0, target = 0;  // still: how far it has slid up. Scrolling: how bright its line is
    bool leaving = true;          // scrolling: no more columns are fed in at the seam
    long feedEnd = LONG_MIN;      // scrolling, while leaving: the first loop position that isn't fed

    bool still() const { return fx != ring::FX_SCROLL && strip.n <= ring::STILL_MAX; }
    ring::Scrolled at(uint32_t now) const { return ring::scrolled(now - start, cfg.speed, ring::ENTER_STEP); }
    bool finished(uint32_t now) const {
      if (still()) return level <= 0 && target <= 0;
      return leaving && at(now).step >= feedEnd && level <= 0;
    }
    void reset() {  // off the ring
      level = target = 0;
      leaving = true;
      feedEnd = LONG_MIN;
    }
    void begin(uint32_t now) {
      start = now;
      level = 0;
      target = 1;
      leaving = false;
    }
    void depart(uint32_t now) {
      target = 0;
      if (leaving) return;
      leaving = true;
      feedEnd = at(now).step + ring::W;  // what is on the ring now runs round and out at the seam
    }
    void ramp(uint32_t dt) {
      float step = dt / (still() ? SLIDE_MS : FADE_MS);
      if (target > level) level = level + step < target ? level + step : target;
      else level = level - step > target ? level - step : target;
    }
    void draw(ring::Canvas& c, uint32_t now) const {
      float k = fx == ring::FX_PULSE ? ring::swell(now - start) : 1;
      if (still()) {
        ring::still(c, strip, k);
        c.row(ring::LINE_ROW, ring::scale(color, 0.6f * k));
        ring::slide(c, (1 - level) * ring::H);
      } else {
        ring::Scrolled s = at(now);
        ring::scroll(c, strip, s.step, s.part, k, 0, leaving ? feedEnd : ring::FED_TO_ANY);
        c.row(ring::LINE_ROW, ring::scale(color, 0.6f * k * level));
      }
    }
  };
  State states[2];
  int cur = 0;  // the other one is the sign leaving
  ring::Canvas other;
  uint32_t last = 0;

 public:
  const char* route() const override { return "/api/sign"; }
  bool configure(const Args& args) override {
    String t = args.get("text").substring(0, 120);
    if (!t.length()) return false;
    String f = args.get("fx");
    ring::RGB color = parseColor(args.get("color"), {255, 0, 0});
    ring::Fx fx = f == "steady" ? ring::FX_STEADY : f == "pulse" ? ring::FX_PULSE : ring::FX_SCROLL;
    uint32_t now = millis();
    State& s = states[cur];
    bool onRing = !s.finished(now);
    if (onRing && s.text == t && s.fx == fx && s.color.r == color.r && s.color.g == color.g && s.color.b == color.b) return true;
    if (onRing) {  // the sign on the ring leaves, and the new one arrives behind it
      s.depart(now);
      cur ^= 1;
    }
    State& n = states[cur];
    n.text = t;
    n.color = color;
    n.fx = fx;
    n.strip.clear();
    n.strip.text(t.c_str(), color);
    n.begin(now);
    return true;
  }
  void enter(uint32_t now, Entry how) override {
    if (how == FRESH) {
      states[cur ^ 1].reset();
      states[cur].begin(now);
      return;
    }
    states[cur].target = 1;  // back from where it got to
    states[cur].leaving = false;
  }
  void leave(uint32_t now) override {
    states[0].depart(now);
    states[1].depart(now);
  }
  void draw(Frame& f) override {
    uint32_t dt = last ? f.now - last : 0;
    last = f.now;
    if (dt > 100) dt = 100;
    for (State& s : states) s.ramp(dt);
    State& old = states[cur ^ 1];
    states[cur].draw(f.canvas, f.now);
    if (old.finished(f.now)) return;
    other.clear();
    old.draw(other, f.now);
    ring::merge(f.canvas, other);
  }
  String describe() const override { return "Showing the sign " + states[cur].text; }
  Leave leaveStyle() const override { return CUSTOM; }
  bool gone(float) const override { return states[0].finished(last) && states[1].finished(last); }
};
}  // namespace

Mode& modes::sign() {
  static Sign s;
  return s;
}
