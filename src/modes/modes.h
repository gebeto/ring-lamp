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

Mode& current();
// Shows a mode. A transient mode (timer, done) remembers the mode it covers.
void show(Mode& next);
void resume();  // back to the mode a transient mode covered
// Draws the current mode. If it switches to another mode, that one is drawn instead, in the same frame.
void frame(ring::Canvas& canvas, uint32_t now);
}  // namespace modes
