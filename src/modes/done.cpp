// After a timer: DONE for a minute, then back to what was showing before the timer.
#include "modes.h"
#include "ring/text.h"
#include "settings.h"

namespace {
class Done : public Mode {
 public:
  void draw(Frame& f) override {
    if (f.age > 60000) { modes::resume(); return; }
    ring::RGB green = ring::hex(0x00c828);
    f.strip.clear();
    f.strip.text("DONE", green);
    ring::scrollFor(f.canvas, f.strip, f.age, cfg.speed);
    f.canvas.row(7, ring::scale(green, ring::swell(f.age)));
  }
  String describe() const override { return "Timer done"; }
  bool transient() const override { return true; }
};
}  // namespace

Mode& modes::done() {
  static Done d;
  return d;
}
