// Round ticker lamp and desk sign.
// Board: ESP32-C3 Super Mini, built with PlatformIO (see platformio.ini). Needs Arduino core 3.x. No extra libraries.
//
// Where things are:
//   config.h            network names; the data pin comes from the board profile (include/ring/board.h)
//   settings.h/.cpp     the saved settings (Preferences)
//   clock.h/.cpp        local time
//   panel.h/.cpp        LED output, night dimming, current limit
//   weather.h/.cpp      weather and town lookup, in a background task
//   wifi_link.h/.cpp    home network, setup network and captive page, mDNS
//   web.h/.cpp          the web page and /api routes
//   modes/              one file per display mode, plus modes.cpp to switch between them
//   include/ring/       drawing code, free of hardware calls
#include <Arduino.h>

#include "modes/modes.h"
#include "panel.h"
#include "settings.h"
#include "weather.h"
#include "web.h"
#include "wifi_link.h"

ring::Canvas canvas;

void setup() {
  Serial.begin(115200);
  Serial.println("Ring lamp starting");
  settings::load();
  panel::begin();
  weather::begin();
  wifi::begin();
  web::begin();
  // Start on the campfire, or on the ticker while the setup network is open so its hint shows.
  modes::show(wifi::setupActive() ? modes::ticker() : modes::lamp());
}

void loop() {
  static uint32_t last = 0, worst = 0;  // the slowest frame of the switch going on, in microseconds
  web::handle();
  wifi::keep();
  if (millis() - last >= 16) {  // about 60 frames a second, so that fades look smooth
    last = millis();
    uint32_t start = micros();
    modes::frame(canvas, millis());
    uint32_t took = micros() - start;
    if (modes::changing()) {
      if (took > worst) worst = took;
    } else if (worst) {
      Serial.printf("Switch done. Slowest frame: %u us\n", (unsigned)worst);  // must stay under 16000
      worst = 0;
    }
    panel::show(canvas, modes::current().dims());
  }
  delay(1);
}
