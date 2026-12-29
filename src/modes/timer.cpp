// A countdown shown over another mode. When it runs out, Done is shown.
#include "modes.h"
#include "ring/timer.h"

namespace {
class Timer : public Mode {
  uint32_t endsAt = 0, total = 0;

 public:
  const char* route() const override { return "/api/timer"; }
  bool configure(const Args& args) override {
    int minutes = constrain((int)args.get("min").toInt(), 0, 99);
    if (minutes <= 0) {  // stop
      if (modes::current().transient()) modes::resume();
      return false;
    }
    total = minutes * 60000UL;
    endsAt = millis() + total;
    return true;
  }
  void draw(Frame& f) override {
    int32_t left = (int32_t)(endsAt - f.now);
    if (left > 0) ring::drawTimer(f.canvas, f.strip, left, total);
    else modes::show(modes::done());
  }
  String describe() const override { return "Timer: " + String((endsAt - millis() + 59999) / 60000) + " min left"; }
  bool transient() const override { return true; }
};
}  // namespace

Mode& modes::timer() {
  static Timer t;
  return t;
}
