// The ring as a lamp: fires, rainbow, plasma, lava lamp, warm white or a chosen color.
#include "modes.h"
#include "ring/effects.h"
#include "settings.h"

namespace {
class Lamp : public Mode {
  ring::Effects effects;
  ring::Effect effect = ring::FIRE;  // campfire until a request picks another effect: the lamp starts on it
  ring::RGB color = ring::hex(0xff8a2a);

 public:
  const char* route() const override { return "/api/lamp"; }
  bool configure(const Args& args) override {
    String e = args.get("effect");
    effect = e == "fire" ? ring::FIRE : e == "calm" ? ring::CALM : e == "blaze" ? ring::BLAZE : e == "rainbow" ? ring::RAINBOW : e == "plasma" ? ring::PLASMA : e == "lava" ? ring::LAVA : e == "solid" ? ring::SOLID : ring::WARM;
    color = parseColor(args.get("color"), ring::hex(0xff8a2a));
    return true;
  }
  void draw(Frame& f) override {
    effects.intensity = cfg.fire / 100.0f;
    effects.draw(f.canvas, effect, color, f.now);
  }
  String describe() const override { return "Lamp on"; }
};
}  // namespace

Mode& modes::lamp() {
  static Lamp l;
  return l;
}
