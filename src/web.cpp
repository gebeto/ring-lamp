#include "web.h"

#include <WebServer.h>
#include <WiFi.h>

#include "modes/modes.h"
#include "page.h"
#include "settings.h"
#include "weather.h"
#include "wifi_link.h"

namespace web {
namespace {
WebServer server(80);

struct WebArgs : Args {
  bool has(const char* name) const override { return server.hasArg(name); }
  String get(const char* name) const override { return server.arg(name); }
};

String jsonText(const String& s) {
  String out = "\"";
  char hex[8];
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (c == '"' || c == '\\') { out += '\\'; out += c; }
    else if ((uint8_t)c < 32) { snprintf(hex, sizeof hex, "\\u%04x", c); out += hex; }
    else out += c;
  }
  return out + "\"";
}
void sendState() {
  bool online = wifi::online();
  String s = "{\"now\":" + jsonText(modes::current().describe()) + ",\"online\":" + (online ? "true" : "false") + ",\"text\":" + jsonText(cfg.text) + ",\"city\":" + jsonText(cfg.city);
  s += ",\"units\":\"" + String(cfg.fahrenheit ? "f" : "c") + "\",\"speed\":" + cfg.speed + ",\"nf\":" + cfg.nightFrom + ",\"nt\":" + cfg.nightTo + ",\"nb\":" + cfg.nightBright;
  s += ",\"ma\":" + String(cfg.limitMa) + ",\"bright\":" + cfg.bright + ",\"fire\":" + cfg.fire + ",\"corner\":" + cfg.layout.corner + ",\"turn\":" + cfg.layout.turn;
  s += ",\"zig\":" + String(cfg.layout.zigzag ? "true" : "false") + ",\"rows\":" + (cfg.layout.byRows ? "true" : "false");
  s += ",\"cols\":" + String(ring::W) + ",\"maMin\":" + RING_MA_MIN + ",\"maMax\":" + RING_MA_MAX + "}";  // the board's limits, for the page
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", s);
}
// Saves a number setting if the link has it.
void numberArg(const char* name, int low, int high, int& value) {
  if (!server.hasArg(name) || !server.arg(name).length()) return;
  int v = constrain((int)server.arg(name).toInt(), low, high);
  if (v == value) return;
  value = v;
  settings::store().putInt(name, v);
}
void handleSet() {
  Preferences& store = settings::store();
  if (server.hasArg("text")) {
    cfg.text = server.arg("text").substring(0, 240);
    store.putString("text", cfg.text);
  }
  if (server.hasArg("units")) {
    cfg.fahrenheit = server.arg("units") == "f";
    store.putBool("fahr", cfg.fahrenheit);
  }
  numberArg("bright", 5, 255, cfg.bright);
  numberArg("nb", 0, 255, cfg.nightBright);
  numberArg("nf", 0, 23, cfg.nightFrom);
  numberArg("nt", 0, 23, cfg.nightTo);
  numberArg("ma", RING_MA_MIN, RING_MA_MAX, cfg.limitMa);
  numberArg("speed", 3, 20, cfg.speed);
  numberArg("fire", 0, 100, cfg.fire);
  if (server.hasArg("corner")) store.putUChar("corner", cfg.layout.corner = constrain((int)server.arg("corner").toInt(), 0, 3));
  if (server.hasArg("turn")) store.putUChar("turn", cfg.layout.turn = constrain((int)server.arg("turn").toInt(), 0, ring::W - 1));
  if (server.hasArg("zig")) store.putBool("zig", cfg.layout.zigzag = server.arg("zig") == "1");
  if (server.hasArg("rows")) store.putBool("rows", cfg.layout.byRows = server.arg("rows") == "1");
  if (server.hasArg("city")) {
    String city = server.arg("city").substring(0, 120);
    city.trim();
    if (city != cfg.city) {
      cfg.city = city;
      cfg.placed = false;
      store.putString("city", city);
      store.putBool("placed", false);
      weather::setCity(city);
    }
  }
  sendState();
}
}  // namespace

void begin() {
  server.on("/", [] { server.send(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/state", [] {
    // Until a town is set, the phone's time zone is used.
    if (!cfg.placed && server.hasArg("tz")) {
      int32_t offset = constrain((int)server.arg("tz").toInt(), -720, 840) * 60;
      if (offset != cfg.utcOffset) settings::store().putInt("offset", cfg.utcOffset = offset);
    }
    sendState();
  });
  for (Mode* m : modes::all()) {
    if (!m->route()) continue;
    server.on(m->route(), [m] {
      WebArgs args;
      if (m->configure(args)) modes::show(*m);
      sendState();
    });
  }
  server.on("/api/set", handleSet);
  server.on("/api/scan", [] {
    int n = WiFi.scanNetworks();
    String s = "[";
    for (int i = 0; i < n; i++) s += (i ? "," : "") + jsonText(WiFi.SSID(i));
    WiFi.scanDelete();
    server.send(200, "application/json", s + "]");
  });
  server.on("/api/wifi", HTTP_POST, [] {
    if (!server.arg("ssid").length()) { server.send(400, "text/plain", "No network name"); return; }
    settings::saveWifi(server.arg("ssid"), server.arg("pass"));
    server.send(200, "application/json", "{\"now\":\"Saved. The lamp is restarting. Join your own Wi-Fi, then open http://ringlamp.local\",\"online\":true}");
    delay(800);
    ESP.restart();
  });
  // While the lamp has its own network, every address leads to its page.
  server.onNotFound([] {
    if (!wifi::setupActive()) { server.send(404, "text/plain", "Not found"); return; }
    server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/");
    server.send(302, "text/plain", "");
  });
  server.begin();
}

void handle() { server.handleClient(); }
}  // namespace web
