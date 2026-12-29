#include "modes.h"

namespace modes {
namespace {
ring::Strip strip;  // shared by every mode
Mode* shown = nullptr;
Mode* previous = nullptr;  // what a timer returns to
uint32_t shownAt = 0;
}  // namespace

List all() {
  static Mode* const ALL[] = {&ticker(), &sign(), &timer(), &done(), &lamp(), &test()};
  return {ALL, sizeof ALL / sizeof *ALL};
}

Mode& current() { return shown ? *shown : ticker(); }

void show(Mode& next) {
  if (next.transient() && !current().transient()) previous = &current();
  shown = &next;
  shownAt = millis();
  next.enter(shownAt);
}

void resume() { show(previous ? *previous : ticker()); }

void frame(ring::Canvas& canvas, uint32_t now) {
  Mode* m = &current();
  canvas.clear();
  Frame f{canvas, strip, now, now - shownAt};
  m->draw(f);
  if (&current() != m) {
    canvas.clear();
    Frame g{canvas, strip, now, 0};
    current().draw(g);
  }
}
}  // namespace modes
