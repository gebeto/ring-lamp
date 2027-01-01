// After a timer: DONE for a minute, then back to what was showing before the timer.
// DONE arrives at the seam and runs out at it. Its pulsing row above it fades in and out.
#include "modes.h"
#include "ring/text.h"
#include "settings.h"

namespace {
const float FADE_MS = 400;
const ring::RGB GREEN = {0x00, 0xc8, 0x28};

class Done : public Mode {
  ring::Strip strip;
  uint32_t start = 0, last = 0;  // when it started to arrive, and the last frame
  float line = 0, target = 0;    // how bright the pulsing row is
  bool leaving = false;          // no more columns are fed in at the seam
  long feedEnd = 0;              // while leaving, the first loop position that isn't fed

  ring::Scrolled at(uint32_t now) const { return ring::scrolled(now - start, cfg.speed, ring::ENTER_STEP); }

 public:
  void enter(uint32_t now, Entry how) override {
    if (how == FRESH) {
      strip.clear();
      strip.text("DONE", GREEN);
      start = now;
      line = 0;
    }
    target = 1;
    leaving = false;
  }
  void leave(uint32_t now) override {
    target = 0;
    if (leaving) return;
    leaving = true;
    feedEnd = at(now).step + ring::W;  // what is on the ring now runs round and out at the seam
  }
  void draw(Frame& f) override {
    if (f.age > 60000) modes::resume();  // ignored while it leaves
    uint32_t dt = last ? f.now - last : 0;
    last = f.now;
    float step = (dt > 100 ? 100 : dt) / FADE_MS;
    line = target > line ? (line + step < target ? line + step : target) : (line - step > target ? line - step : target);
    ring::Scrolled s = at(f.now);
    ring::scroll(f.canvas, strip, s.step, s.part, 1, 0, leaving ? feedEnd : ring::FED_TO_ANY);
    f.canvas.row(ring::LINE_ROW, ring::scale(GREEN, ring::swell(f.age) * line));
  }
  String describe() const override { return "Timer done"; }
  bool transient() const override { return true; }
  Leave leaveStyle() const override { return CUSTOM; }
  bool gone(float) const override { return leaving && at(last).step >= feedEnd && line <= 0; }
};
}  // namespace

Mode& modes::done() {
  static Done d;
  return d;
}
