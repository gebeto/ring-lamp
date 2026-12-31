// The display modes, and switching between them.
#pragma once
#include <stddef.h>

#include "mode.h"

namespace modes {
Mode& ticker();
Mode& sign();
Mode& timer();
Mode& done();
Mode& lamp();
Mode& test();

struct List {
  Mode* const* first;
  size_t count;
  Mode* const* begin() const { return first; }
  Mode* const* end() const { return first + count; }
};
List all();  // every mode, for the web routes

Mode& current();  // the mode arriving or shown: the page's state line and night dimming follow it
bool changing();  // a mode is still leaving
// Shows a mode: the current one leaves while this one arrives. A transient mode (timer, done) remembers the mode it
// covers. Ignored while a leaving mode is drawn: only the arriving or shown mode may switch modes.
void show(Mode& next);
void resume();  // back to the mode a transient mode covered
// Draws the leaving and the arriving mode, each with its own animation, merged into one picture.
void frame(ring::Canvas& canvas, uint32_t now);
}  // namespace modes
