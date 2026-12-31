// What every display mode provides. To add a mode: one new file here, plus one line in modes.cpp.
//
// Switching: modes.cpp has two slots, the mode leaving and the mode arriving (or shown). On a switch both are drawn
// every frame, each into its own canvas, and merged pixel by pixel, keeping the brighter value of each color.
// A new mode needs no code for this: by default (FADE) the engine fades it in when it arrives and out when it leaves.
// A mode that animates itself returns CUSTOM from leaveStyle(), draws from Frame's stage and level (or its own state,
// told by enter() and leave()), and says with gone() when it has left. Only the arriving or shown mode may switch
// modes: modes::show() and modes::resume() are ignored while the leaving mode draws.
#pragma once
#include <Arduino.h>

#include "ring/canvas.h"
#include "ring/color.h"
#include "ring/strip.h"

// Where a mode is in a switch. Two modes can be on the ring at once: one leaving and one arriving.
enum Stage { ENTER, SHOW, LEAVE };
// How a mode arrives and leaves. FADE: the engine fades its picture in and out, and the mode needs no code for it.
// CUSTOM: the mode draws its own enter and leave from Frame's stage and level, and says with gone() when it has left.
enum Leave { FADE, CUSTOM };

// What a mode draws into. A mode that draws text keeps its own ring::Strip.
struct Frame {
  ring::Canvas& canvas;  // this mode's own: the engine merges it with the other mode's picture
  uint32_t now;          // millis()
  uint32_t age;          // ms since the mode was shown
  Stage stage;
  float level;           // 0 = gone, 1 = fully shown. Moves up while it arrives and down while it leaves
};

// The parameters of a request, without the web server.
struct Args {
  virtual bool has(const char* name) const = 0;
  virtual String get(const char* name) const = 0;

 protected:
  ~Args() = default;
};

// How a mode is shown: FRESH from nothing, BACK while it was still leaving (it comes back from where it got to).
// A mode that is already shown and is requested again gets no enter() call: configure() alone changes it in place.
enum Entry { FRESH, BACK };

struct Mode {
  virtual const char* route() const { return nullptr; }  // e.g. "/api/sign"; null = no route
  // Reads the request. Must check everything before changing anything: false = leave the mode as it was and don't show it.
  virtual bool configure(const Args&) { return true; }
  virtual void enter(uint32_t now, Entry how) {}  // called when it starts to arrive
  virtual void leave(uint32_t now) {}             // called when it starts to leave
  virtual void draw(Frame& f) = 0;
  virtual String describe() const = 0;  // the "now" line on the page
  virtual bool transient() const { return false; }  // shown over another mode, which comes back after it
  virtual bool dims() const { return true; }        // follows the night brightness
  virtual Leave leaveStyle() const { return FADE; }
  // For a CUSTOM mode: its leave has finished, so it can be taken off. `level` is Frame's level.
  virtual bool gone(float level) const { return level <= 0; }

 protected:
  ~Mode() = default;
};

// "ff8800" or "#ff8800", else the fallback.
inline ring::RGB parseColor(String c, ring::RGB fallback) {
  if (c.startsWith("#")) c.remove(0, 1);
  if (c.length() != 6) return fallback;
  char* end;
  uint32_t v = strtoul(c.c_str(), &end, 16);
  return *end ? fallback : ring::hex(v);
}
