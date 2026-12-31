// Switching between modes. Two slots: the mode arriving or shown ("in"), and the mode leaving ("out").
// Both are drawn every frame, each into its own canvas, and merged by keeping the brighter value of each color.
#include "modes.h"

#include <utility>

namespace modes {
namespace {
const float SLIDE_MS = 500;  // a slide up or down
const float FADE_MS = 400;   // a fade in or out

struct Slot {
  Mode* mode;
  ring::Canvas* canvas;
  Stage stage;
  float level;
  uint32_t shownAt;
};
ring::Canvas canvasA, canvasB;
Slot in{nullptr, &canvasA, ENTER, 0, 0}, out{nullptr, &canvasB, LEAVE, 0, 0};
Mode* previous = nullptr;  // what a timer returns to
bool drawingOut = false;   // a leaving mode can't switch modes
uint32_t lastFrame = 0;

void ramp(Slot& s, uint32_t dt) {
  float step = dt / (s.mode->leaveStyle() == FADE ? FADE_MS : SLIDE_MS);
  if (s.stage == LEAVE) {
    s.level = s.level > step ? s.level - step : 0;
  } else {
    s.level = s.level + step < 1 ? s.level + step : 1;
    if (s.level >= 1) s.stage = SHOW;
  }
}
void paint(Slot& s, uint32_t now) {
  s.canvas->clear();
  Frame f{*s.canvas, now, now - s.shownAt, s.stage, s.level};
  s.mode->draw(f);
  if (s.mode->leaveStyle() == FADE) ring::dim(*s.canvas, s.level);
}
bool finished(const Slot& s) { return s.mode->leaveStyle() == FADE ? s.level <= 0 : s.mode->gone(s.level); }
}  // namespace

List all() {
  static Mode* const ALL[] = {&ticker(), &sign(), &timer(), &done(), &lamp(), &test()};
  return {ALL, sizeof ALL / sizeof *ALL};
}

Mode& current() { return in.mode ? *in.mode : ticker(); }
bool changing() { return out.mode != nullptr; }

void show(Mode& next) {
  if (drawingOut) return;
  if (next.transient() && !current().transient()) previous = &current();
  if (in.mode == &next) return;  // already arriving or shown: configure() has changed it in place
  uint32_t now = millis();
  if (out.mode == &next) {  // still leaving: it turns round, and the arriving mode leaves from where it got to
    std::swap(in, out);
    in.stage = ENTER;
    out.stage = LEAVE;
    out.mode->leave(now);
    in.mode->enter(now, BACK);
    return;
  }
  if (in.mode) {  // the arriving mode starts to leave. A mode that was still leaving is taken off at once
    std::swap(in, out);
    out.stage = LEAVE;
    out.mode->leave(now);
  }
  in.mode = &next;  // at power-on only this slot is filled, so the first mode arrives onto a dark ring
  in.stage = ENTER;
  in.level = 0;
  in.shownAt = now;
  next.enter(now, FRESH);
}

void resume() { show(previous ? *previous : ticker()); }

void frame(ring::Canvas& canvas, uint32_t now) {
  if (!in.mode) show(ticker());
  uint32_t dt = lastFrame ? now - lastFrame : 0;
  if (dt > 100) dt = 100;  // after a pause, carry on instead of jumping
  lastFrame = now;

  if (out.mode) {
    ramp(out, dt);
    drawingOut = true;
    paint(out, now);
    drawingOut = false;
    if (finished(out)) out.mode = nullptr;
  }
  Mode* drawn = in.mode;
  ramp(in, dt);
  paint(in, now);
  if (in.mode != drawn) paint(in, now);  // it switched to another mode: draw that one too, in the same frame

  canvas = *in.canvas;
  if (out.mode) ring::merge(canvas, *out.canvas);
}
}  // namespace modes
