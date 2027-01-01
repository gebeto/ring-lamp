// A line of text laid out as columns.
#pragma once
#include <stdint.h>

#include "color.h"
#include "font.h"

namespace ring {

const int MAX_STRIP = 1200; // longest text, in columns

// A line of text as columns, each with its own color.
struct Strip {
  uint8_t bits[MAX_STRIP];
  RGB color[MAX_STRIP];
  int n = 0;
  void clear() { n = 0; }
  void column(uint8_t b, RGB c) {
    if (n < MAX_STRIP) { bits[n] = b; color[n] = c; n++; }
  }
  void gap(int count) { while (count-- > 0) column(0, {0, 0, 0}); }
  // Adds text with one empty column between letters. UTF-8 is read, but only ASCII and the degree sign have letters.
  void text(const char* s, RGB c) {
    bool first = true;
    while (*s) {
      uint8_t ch = (uint8_t)*s++;
      const uint8_t* glyph;
      int from = 0, to = 4;
      if (ch >= 0x80) {
        uint8_t next = (uint8_t)*s;
        while (((uint8_t)*s & 0xC0) == 0x80) s++;
        if (ch == 0xC2 && next == 0xB0) { glyph = DEGREE; to = 2; }
        else glyph = FONT['?' - 32];
      } else if (ch < 32 || ch > 126) {
        glyph = FONT['?' - 32];
      } else {
        glyph = FONT[ch - 32];
      }
      if (glyph == FONT[0]) {
        to = 0;  // a space is one column, plus the gap on each side
      } else {
        while (from < to && !glyph[from]) from++;
        while (to > from && !glyph[to]) to--;
      }
      if (!first) gap(1);
      first = false;
      for (int i = from; i <= to; i++) column(glyph[i], c);
    }
  }
  // Adds the digits of `s` in the narrow 3x7 font, with one empty column between them. Anything else is skipped.
  void digits(const char* s, RGB c) {
    bool first = true;
    for (; *s; s++) {
      if (*s < '0' || *s > '9') continue;
      if (!first) gap(1);
      first = false;
      for (int i = 0; i < 3; i++) column(NARROW_DIGITS[*s - '0'][i], c);
    }
  }
};

}  // namespace ring
