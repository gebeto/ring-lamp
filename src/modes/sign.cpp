// A word or short message, scrolling, steady or pulsing, with a line under it.
#include "modes.h"
#include "ring/text.h"
#include "settings.h"

namespace {
class Sign : public Mode {
  String text;
  ring::RGB color = {255, 0, 0};
  ring::Fx fx = ring::FX_SCROLL;

 public:
  const char* route() const override { return "/api/sign"; }
  bool configure(const Args& args) override {
    String t = args.get("text").substring(0, 120);
    if (!t.length()) return false;
    String f = args.get("fx");
    text = t;
    color = parseColor(args.get("color"), {255, 0, 0});
    fx = f == "steady" ? ring::FX_STEADY : f == "pulse" ? ring::FX_PULSE : ring::FX_SCROLL;
    return true;
  }
  void draw(Frame& f) override {
    f.strip.clear();
    f.strip.text(text.c_str(), color);
    ring::drawSign(f.canvas, f.strip, color, fx, f.age, cfg.speed);
  }
  String describe() const override { return "Showing the sign " + text; }
};
}  // namespace

Mode& modes::sign() {
  static Sign s;
  return s;
}
