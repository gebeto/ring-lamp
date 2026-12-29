// Reading numbers from a small JSON reply.
#pragma once
#include <stdio.h>
#include <string.h>

namespace ring {

// Finds "key":number after `from` in a small JSON reply.
inline bool jsonNumber(const char* json, const char* from, const char* key, double* out) {
  const char* p = from ? strstr(json, from) : json;
  if (!p) return false;
  if (from) p += strlen(from);
  char quoted[48];
  snprintf(quoted, sizeof quoted, "\"%s\":", key);
  p = strstr(p, quoted);
  if (!p) return false;
  return sscanf(p + strlen(quoted), " %lf", out) == 1;
}

}  // namespace ring
