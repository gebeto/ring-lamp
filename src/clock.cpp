#include "clock.h"

#include "settings.h"

bool localTime(struct tm* t) {
  time_t now = time(nullptr);
  if (now < 1700000000) return false;  // the clock isn't set yet
  now += cfg.utcOffset;
  gmtime_r(&now, t);
  return true;
}
