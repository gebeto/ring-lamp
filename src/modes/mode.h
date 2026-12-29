// What every display mode provides. To add a mode: one new file here, plus one line in modes.cpp.
#pragma once
#include <Arduino.h>

#include "ring/canvas.h"
#include "ring/color.h"
#include "ring/strip.h"

// What a mode draws into. The strip is shared by every mode: don't expect it to survive a switch.
struct Frame {
  ring::Canvas& canvas;
  ring::Strip& strip;
  uint32_t now;  // millis()
  uint32_t age;  // ms since the mode was shown
};

// The parameters of a request, without the web server.
struct Args {
  virtual bool has(const char* name) const = 0;
  virtual String get(const char* name) const = 0;

 protected:
  ~Args() = default;
};

struct Mode {
  virtual const char* route() const { return nullptr; }  // e.g. "/api/sign"; null = no route
  // Reads the request. Must check everything before changing anything: false = leave the mode as it was and don't show it.
  virtual bool configure(const Args&) { return true; }
  virtual void enter(uint32_t now) {}  // called when it is shown
  virtual void draw(Frame& f) = 0;
  virtual String describe() const = 0;  // the "now" line on the page
  virtual bool transient() const { return false; }  // shown over another mode, which comes back after it
  virtual bool dims() const { return true; }        // follows the night brightness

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
