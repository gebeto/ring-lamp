// Time, date, weather and the saved message, scrolling round.
#include "clock.h"
#include "config.h"
#include "modes.h"
#include "ring/text.h"
#include "ring/weather_codes.h"
#include "settings.h"
#include "weather.h"
#include "wifi_link.h"

namespace {
class Ticker : public Mode {
  long column = 0;
  uint32_t moved = 0, built = 0;

  void build(ring::Strip& strip) {
    static const char* const DAYS[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
    static const char* const MONTHS[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
    char line[48];
    struct tm t;
    strip.clear();
    if (wifi::setupActive()) {
      snprintf(line, sizeof line, "WI-FI: %s", SETUP_WIFI);
      strip.text(line, ring::hex(0x00c8a0));
      strip.gap(6);
    }
    if (localTime(&t)) {
      snprintf(line, sizeof line, "%02d:%02d", t.tm_hour, t.tm_min);
      strip.text(line, ring::hex(0xffc890));
      strip.gap(6);
      snprintf(line, sizeof line, "%s %d %s", DAYS[t.tm_wday], t.tm_mday, MONTHS[t.tm_mon]);
      strip.text(line, ring::hex(0x00b4a0));
    } else if (!wifi::setupActive()) {
      strip.text("HELLO", ring::hex(0xffc890));
    }
    weather::Snapshot w = weather::read();
    if (w.known) {
      float value = cfg.fahrenheit ? w.temperature * 9 / 5 + 32 : w.temperature;
      snprintf(line, sizeof line, "%d\xC2\xB0%s %s", (int)lroundf(value), cfg.fahrenheit ? "F" : "C", ring::weatherWord(w.code));
      strip.gap(6);
      strip.text(line, ring::weatherColor(w.code));
    }
    if (cfg.text.length()) {
      strip.gap(6);
      strip.text(cfg.text.c_str(), ring::hex(0xff5a28));
    }
    strip.gap(5);
  }

 public:
  const char* route() const override { return "/api/ticker"; }
  void draw(Frame& f) override {
    uint32_t now = f.now;
    uint32_t step = 1000 / cfg.speed;
    if (now - moved > 1000) moved = now;
    while (now - moved >= step) { moved += step; column++; }
    if (now - built > 1000 || !built || f.age < 50) { build(f.strip); built = now; }
    column %= ring::loopLength(f.strip.n);
    ring::scroll(f.canvas, f.strip, column, (now - moved) / (float)step);
  }
  String describe() const override {
    return weather::placeFailed() ? "Showing the ticker. That town wasn't found." : "Showing the ticker";
  }
};
}  // namespace

Mode& modes::ticker() {
  static Ticker t;
  return t;
}
