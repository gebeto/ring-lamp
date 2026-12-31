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
  long column = 0;  // the scroll step; see ring::scroll
  uint32_t moved = 0, built = 0;
  bool leaving = false;  // no more columns are fed in at the seam
  long feedEnd = 0;      // while leaving, the first loop position that isn't fed
  ring::Strip strip;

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
  // Arrives at the seam, from the start of its text, in step with any text leaving at the same moment.
  void enter(uint32_t now, Entry how) override {
    if (how == FRESH) {
      column = ring::ENTER_STEP;
      moved = now;
      built = 0;
    }
    leaving = false;  // shown again while leaving: the columns not fed come back at the seam, at the back
  }
  void leave(uint32_t now) override {
    leaving = true;
    feedEnd = column + ring::W;  // what is on the ring now runs round and out at the seam
  }
  void draw(Frame& f) override {
    uint32_t now = f.now;
    uint32_t step = 1000 / cfg.speed;
    if (now - moved > 1000) moved = now;
    while (now - moved >= step) { moved += step; column++; }
    if (now - built > 1000 || !built) { build(strip); built = now; }
    int len = ring::loopLength(strip.n);
    if (!leaving && column >= len) column %= len;  // not while leaving: feedEnd counts from the step it left at
    ring::scroll(f.canvas, strip, column, (now - moved) / (float)step, 1, 0, leaving ? feedEnd : ring::FED_TO_ANY);
  }
  Leave leaveStyle() const override { return CUSTOM; }
  bool gone(float) const override { return leaving && column >= feedEnd; }
  String describe() const override {
    return weather::placeFailed() ? "Showing the ticker. That town wasn't found." : "Showing the ticker";
  }
};
}  // namespace

Mode& modes::ticker() {
  static Ticker t;
  return t;
}
