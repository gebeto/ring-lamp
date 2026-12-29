// Words and colors for weather codes.
#pragma once
#include <string.h>

#include "color.h"

namespace ring {

inline const char* weatherWord(int code) {
  if (code == 0 || code == 1) return "CLEAR";
  if (code == 2 || code == 3) return "CLOUDY";
  if (code == 45 || code == 48) return "FOG";
  if (code >= 51 && code <= 57) return "DRIZZLE";
  if ((code >= 61 && code <= 67) || (code >= 80 && code <= 82)) return "RAIN";
  if ((code >= 71 && code <= 77) || code == 85 || code == 86) return "SNOW";
  if (code >= 95 && code <= 99) return "STORM";
  return "";
}
inline RGB weatherColor(int code) {
  const char* w = weatherWord(code);
  if (!strcmp(w, "CLEAR")) return hex(0xffb400);
  if (!strcmp(w, "RAIN") || !strcmp(w, "DRIZZLE")) return hex(0x2a6cff);
  if (!strcmp(w, "SNOW")) return hex(0x9ad0ff);
  if (!strcmp(w, "STORM")) return hex(0xa040ff);
  return hex(0x8aa0b0);
}

}  // namespace ring
