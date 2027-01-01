#include "panel.h"

#include <Arduino.h>

#include "clock.h"
#include "config.h"
#include "ring/layout.h"
#include "ring/power.h"
#include "settings.h"

namespace panel {
namespace {
const int PIXELS = ring::W * ring::H;
uint8_t out[PIXELS][3];
rmt_data_t wave[PIXELS * 24];

void send() {
  int n = 0;
  for (int i = 0; i < PIXELS; i++)
    for (int j = 0; j < 3; j++)
      for (int bit = 7; bit >= 0; bit--) {
        bool one = out[i][j] >> bit & 1;  // in steps of 0.1 microseconds
        wave[n].level0 = 1;
        wave[n].duration0 = one ? 8 : 4;
        wave[n].level1 = 0;
        wave[n].duration1 = one ? 5 : 9;
        n++;
      }
  rmtWrite(DATA_PIN, wave, n, 100);
}

void output(const ring::Canvas& canvas, float k) {
  for (int y = 0; y < ring::H; y++)
    for (int x = 0; x < ring::W; x++) {
      ring::RGB c = canvas.px[y][x];
      uint8_t* p = out[ring::pixelIndex(cfg.layout, x, y)];
      uint8_t r = (uint8_t)(c.r * k + 0.5f), g = (uint8_t)(c.g * k + 0.5f);
      p[0] = RING_ORDER_GRB ? g : r;  // WS2812B usually takes green first; the board profile says
      p[1] = RING_ORDER_GRB ? r : g;
      p[2] = (uint8_t)(c.b * k + 0.5f);
    }
  send();
}
}  // namespace

void begin() {
  if (!rmtInit(DATA_PIN, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_2, 10000000)) Serial.println("The panel's data pin could not be set up.");
  rmtSetEOT(DATA_PIN, 0);
  memset(out, 0, sizeof out);
  send();  // dark until there is something to show
}

void show(const ring::Canvas& canvas, bool allowDim) {
  int bright = cfg.bright;
  struct tm t;
  if (allowDim && localTime(&t)) {
    bool night = cfg.nightFrom <= cfg.nightTo ? t.tm_hour >= cfg.nightFrom && t.tm_hour < cfg.nightTo : t.tm_hour >= cfg.nightFrom || t.tm_hour < cfg.nightTo;
    if (night && cfg.nightBright < bright) bright = cfg.nightBright;
  }
  output(canvas, ring::outputScale(canvas, bright, cfg.limitMa));
}
}  // namespace panel
