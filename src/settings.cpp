#include "settings.h"

Settings cfg;

namespace settings {
namespace {
Preferences prefs;
}

Preferences& store() { return prefs; }

void load() {
  Preferences& store = prefs;
  store.begin("ringlamp");
  cfg.ssid = store.getString("ssid", "Domestos");
  cfg.pass = store.getString("pass", "11112222");
  cfg.city = store.getString("city", "");
  cfg.text = store.getString("text", "");
  cfg.lat = store.getFloat("lat", 0);
  cfg.lon = store.getFloat("lon", 0);
  cfg.placed = store.getBool("placed", false);
  cfg.utcOffset = store.getInt("offset", 0);
  cfg.fahrenheit = store.getBool("fahr", false);
  cfg.bright = constrain(store.getInt("bright", cfg.bright), 5, 255);
  cfg.nightBright = store.getInt("nb", cfg.nightBright);
  cfg.nightFrom = store.getInt("nf", cfg.nightFrom);
  cfg.nightTo = store.getInt("nt", cfg.nightTo);
  cfg.limitMa = constrain(store.getInt("ma", cfg.limitMa), RING_MA_MIN, RING_MA_MAX);
  cfg.speed = store.getInt("speed", cfg.speed);
  cfg.fire = store.getInt("fire", cfg.fire);
  cfg.layout.corner = store.getUChar("corner", cfg.layout.corner);
  cfg.layout.zigzag = store.getBool("zig", cfg.layout.zigzag);
  cfg.layout.byRows = store.getBool("rows", cfg.layout.byRows);
  cfg.layout.turn = constrain(store.getUChar("turn", cfg.layout.turn), 0, ring::W - 1);
}

void saveWifi(const String& ssid, const String& pass) {
  prefs.putString("ssid", ssid);
  prefs.putString("pass", pass);
}
}  // namespace settings
