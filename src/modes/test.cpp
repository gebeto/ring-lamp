// Pixel test: ABC in front with a green line above it, at full brightness, for checking the panel layout.
// On a display too narrow for ABC it shows F, which still gives away a mirror or a flip. A red line means the color order is wrong.
#include "modes.h"

namespace {
class Test : public Mode {
  ring::Strip strip;

 public:
  const char* route() const override { return "/api/test"; }
  void draw(Frame& f) override {
    strip.clear();
    strip.text("ABC", ring::hex(0xffffff));
    if (strip.n > ring::W) {
      strip.clear();
      strip.text("F", ring::hex(0xffffff));
    }
    int left = ring::FRONT - strip.n / 2;
    // The pattern is placed on display rows, so undo the board's row shift that the mapping adds.
    auto row = [](int y) { return (y - RING_LAYOUT_SHIFT + ring::H) % ring::H; };
    for (int i = 0; i < strip.n; i++) {
      f.canvas.set(left + i, row(0), ring::hex(0x00ff00));
      for (int y = 0; y < 7; y++)
        if (strip.bits[i] >> y & 1) f.canvas.set(left + i, row(y + 1), strip.color[i]);
    }
  }
  String describe() const override { return "Showing the pixel test"; }
  bool dims() const override { return false; }
};
}  // namespace

Mode& modes::test() {
  static Test t;
  return t;
}
