// Round ticker lamp and desk sign.
// Board: ESP32-C3 Super Mini, built with PlatformIO (see platformio.ini). Needs Arduino core 3.x. No extra libraries.
#include <Arduino.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include <Preferences.h>
#include <WebServer.h>
#include <WiFi.h>
#include <time.h>

#include "page.h"
#include "ring_core.h"

// ---- Change these only if your wiring differs ----
const int DATA_PIN = 4;                    // to the level shifter, then the panel's DIN (green wire)
const char* const SETUP_WIFI = "RingLamp"; // the lamp's own network, until it knows yours
const char* const SETUP_PASS = "ringlamp";
const char* const HOST = "ringlamp";       // http://ringlamp.local

const int PIXELS = ring::W * ring::H;
enum Mode { TICKER, SIGN, TIMER, DONE, LAMP, TEST };

struct Settings {
  String ssid, pass, city, text;
  float lat = 0, lon = 0;
  bool placed = false;       // lat and lon are known
  int32_t utcOffset = 0;     // seconds, from the weather service or the phone
  bool fahrenheit = false;
  int bright = 90, nightBright = 25, nightFrom = 23, nightTo = 7;
  int limitMa = 2000, speed = 8;
  int fire = 50;             // intensity of the fire effects, 0 to 100
  ring::Layout layout;
} cfg;

struct View {
  Mode mode = TICKER;
  String text;
  ring::RGB color = {255, 0, 0};
  ring::Fx fx = ring::FX_SCROLL;
  ring::Effect effect = ring::WARM;
};
View view, before;           // what is showing, and what a timer returns to
uint32_t shownAt = 0, timerEndsAt = 0, timerTotal = 0;

// Shared with the weather task, under `lock`.
SemaphoreHandle_t lock;
struct Weather {
  bool known = false, placeFound = false, placeFailed = false;
  float temperature = 0, lat = 0, lon = 0;
  int code = -1;
  int32_t utcOffset = 0;
  uint32_t at = 0;
} weather;
String wantedCity;           // a town that still has to be looked up
bool weatherDue = true;

Preferences store;
WebServer server(80);
DNSServer dns;
ring::Canvas canvas;
ring::Strip strip;
ring::Effects effects;
rmt_data_t wave[PIXELS * 24];
bool setupNetwork = false, placeFailed = false;
uint32_t offlineSince = 0, lastTry = 0;

// ---- Settings ----
void loadSettings() {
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
  cfg.bright = store.getInt("bright", cfg.bright);
  cfg.nightBright = store.getInt("nb", cfg.nightBright);
  cfg.nightFrom = store.getInt("nf", cfg.nightFrom);
  cfg.nightTo = store.getInt("nt", cfg.nightTo);
  cfg.limitMa = store.getInt("ma", cfg.limitMa);
  cfg.speed = store.getInt("speed", cfg.speed);
  cfg.fire = store.getInt("fire", cfg.fire);
  cfg.layout.corner = store.getUChar("corner", cfg.layout.corner);
  cfg.layout.zigzag = store.getBool("zig", cfg.layout.zigzag);
  cfg.layout.byRows = store.getBool("rows", cfg.layout.byRows);
  cfg.layout.turn = store.getUChar("turn", cfg.layout.turn);
}

// ---- Panel ----
void showPanel(float k) {
  static uint8_t out[PIXELS][3];
  for (int y = 0; y < ring::H; y++)
    for (int x = 0; x < ring::W; x++) {
      ring::RGB c = canvas.px[y][x];
      uint8_t* p = out[ring::pixelIndex(cfg.layout, x, y)];
      p[0] = (uint8_t)(c.g * k + 0.5f);  // WS2812B takes green first
      p[1] = (uint8_t)(c.r * k + 0.5f);
      p[2] = (uint8_t)(c.b * k + 0.5f);
    }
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

// ---- Weather, in its own task so that the text never stops ----
String fetch(const String& url) {
  NetworkClientSecure client;
  client.setInsecure();  // public weather data only, so the certificate isn't checked
  HTTPClient http;
  http.setTimeout(8000);
  String body;
  if (http.begin(client, url)) {
    if (http.GET() == 200) body = http.getString();
    http.end();
  }
  return body;
}
String urlEncode(const String& s) {
  String out;
  char hex[4];
  for (size_t i = 0; i < s.length(); i++) {
    uint8_t c = s[i];
    if (isalnum(c) || c == '-' || c == '_' || c == '.') out += (char)c;
    else { snprintf(hex, sizeof hex, "%%%02X", c); out += hex; }
  }
  return out;
}
void weatherTask(void*) {
  uint32_t last = 0;
  bool tried = false;
  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(1000));
    if (WiFi.status() != WL_CONNECTED) continue;
    xSemaphoreTake(lock, portMAX_DELAY);
    String city = wantedCity;
    float lat = weather.lat, lon = weather.lon;
    bool placed = weather.placeFound, due = weatherDue;
    xSemaphoreGive(lock);

    if (city.length()) {
      String body = fetch("https://geocoding-api.open-meteo.com/v1/search?count=1&name=" + urlEncode(city));
      if (!body.length()) { vTaskDelay(pdMS_TO_TICKS(15000)); continue; }
      double a, b;
      bool found = ring::jsonNumber(body.c_str(), "\"results\"", "latitude", &a) && ring::jsonNumber(body.c_str(), "\"results\"", "longitude", &b);
      xSemaphoreTake(lock, portMAX_DELAY);
      if (wantedCity == city) {
        wantedCity = "";
        weather.known = false;
        weather.placeFailed = !found;
        weather.placeFound = found;
        if (found) { weather.lat = a; weather.lon = b; weatherDue = true; }
      }
      xSemaphoreGive(lock);
      continue;
    }
    if (!placed) continue;
    if (!due && tried && millis() - last < 15 * 60 * 1000UL) continue;
    last = millis();
    tried = true;
    xSemaphoreTake(lock, portMAX_DELAY);
    weatherDue = false;
    xSemaphoreGive(lock);
    String body = fetch("https://api.open-meteo.com/v1/forecast?current=temperature_2m,weather_code&timezone=auto&latitude=" + String(lat, 4) + "&longitude=" + String(lon, 4));
    double t, code, offset;
    if (ring::jsonNumber(body.c_str(), "\"current\":", "temperature_2m", &t) && ring::jsonNumber(body.c_str(), "\"current\":", "weather_code", &code) &&
        ring::jsonNumber(body.c_str(), nullptr, "utc_offset_seconds", &offset)) {
      xSemaphoreTake(lock, portMAX_DELAY);
      if (weather.lat == lat && weather.lon == lon) {
        weather.known = true;
        weather.temperature = t;
        weather.code = (int)code;
        weather.utcOffset = (int32_t)offset;
        weather.at = millis();
      }
      xSemaphoreGive(lock);
    }
  }
}
// Copies what the task found into the settings.
Weather readWeather() {
  xSemaphoreTake(lock, portMAX_DELAY);
  Weather w = weather;
  xSemaphoreGive(lock);
  placeFailed = w.placeFailed;
  if (w.placeFound && (!cfg.placed || w.lat != cfg.lat || w.lon != cfg.lon)) {
    cfg.placed = true;
    cfg.lat = w.lat;
    cfg.lon = w.lon;
    store.putFloat("lat", cfg.lat);
    store.putFloat("lon", cfg.lon);
    store.putBool("placed", true);
  }
  if (w.known && w.utcOffset != cfg.utcOffset) {
    cfg.utcOffset = w.utcOffset;
    store.putInt("offset", cfg.utcOffset);
  }
  if (w.known && millis() - w.at > 2 * 60 * 60 * 1000UL) w.known = false;  // too old to show
  return w;
}

// ---- What to show ----
bool localTime(struct tm* t) {
  time_t now = time(nullptr);
  if (now < 1700000000) return false;  // the clock isn't set yet
  now += cfg.utcOffset;
  gmtime_r(&now, t);
  return true;
}
void show(const View& v) {
  view = v;
  shownAt = millis();
}
void startTimer(int minutes) {
  bool running = view.mode == TIMER || view.mode == DONE;
  if (minutes <= 0) {
    if (running) show(before);
    return;
  }
  if (!running) before = view;
  View v;
  v.mode = TIMER;
  timerTotal = minutes * 60000UL;
  timerEndsAt = millis() + timerTotal;
  show(v);
}
void buildTicker() {
  static const char* const DAYS[] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
  static const char* const MONTHS[] = {"JAN", "FEB", "MAR", "APR", "MAY", "JUN", "JUL", "AUG", "SEP", "OCT", "NOV", "DEC"};
  char line[48];
  struct tm t;
  strip.clear();
  if (setupNetwork) {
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
  } else if (!setupNetwork) {
    strip.text("HELLO", ring::hex(0xffc890));
  }
  Weather w = readWeather();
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
void draw() {
  uint32_t now = millis(), age = now - shownAt;
  canvas.clear();
  if (view.mode == TIMER) {
    int32_t left = (int32_t)(timerEndsAt - now);
    if (left > 0) ring::drawTimer(canvas, strip, left, timerTotal);
    else { view.mode = DONE; shownAt = now; age = 0; }
  }
  if (view.mode == DONE && age > 60000) show(before), age = 0;
  switch (view.mode) {
    case TICKER: {
      static long column = 0;
      static uint32_t moved = 0, built = 0;
      uint32_t step = 1000 / cfg.speed;
      if (now - moved > 1000) moved = now;
      while (now - moved >= step) { moved += step; column++; }
      if (now - built > 1000 || !built || age < 50) { buildTicker(); built = now; }
      column %= ring::loopLength(strip.n);
      ring::scroll(canvas, strip, column, (now - moved) / (float)step);
      break;
    }
    case SIGN:
      strip.clear();
      strip.text(view.text.c_str(), view.color);
      ring::drawSign(canvas, strip, view.color, view.fx, age, cfg.speed);
      break;
    case DONE: {
      ring::RGB green = ring::hex(0x00c828);
      strip.clear();
      strip.text("DONE", green);
      ring::scrollFor(canvas, strip, age, cfg.speed);
      canvas.row(7, ring::scale(green, ring::swell(age)));
      break;
    }
    case LAMP:
      effects.intensity = cfg.fire / 100.0f;
      effects.draw(canvas, view.effect, view.color, now);
      break;
    case TEST: {
      strip.clear();
      strip.text("ABC", ring::hex(0xffffff));
      int left = ring::FRONT - strip.n / 2;
      for (int i = 0; i < strip.n; i++) {
        canvas.set(left + i, 0, ring::hex(0x00ff00));
        for (int y = 0; y < 7; y++)
          if (strip.bits[i] >> y & 1) canvas.set(left + i, y + 1, strip.color[i]);
      }
      break;
    }
    default: break;
  }
  int bright = cfg.bright;
  struct tm t;
  if (localTime(&t) && view.mode != TEST) {
    bool night = cfg.nightFrom <= cfg.nightTo ? t.tm_hour >= cfg.nightFrom && t.tm_hour < cfg.nightTo : t.tm_hour >= cfg.nightFrom || t.tm_hour < cfg.nightTo;
    if (night && cfg.nightBright < bright) bright = cfg.nightBright;
  }
  showPanel(ring::outputScale(canvas, bright, cfg.limitMa));
}

// ---- Web page and links ----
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
String describe() {
  switch (view.mode) {
    case TICKER: return placeFailed ? "Showing the ticker. That town wasn't found." : "Showing the ticker";
    case SIGN: return "Showing the sign " + view.text;
    case TIMER: return "Timer: " + String((timerEndsAt - millis() + 59999) / 60000) + " min left";
    case DONE: return "Timer done";
    case LAMP: return "Lamp on";
    default: return "Showing the pixel test";
  }
}
void sendState() {
  bool online = WiFi.status() == WL_CONNECTED;
  String s = "{\"now\":" + jsonText(describe()) + ",\"online\":" + (online ? "true" : "false") + ",\"text\":" + jsonText(cfg.text) + ",\"city\":" + jsonText(cfg.city);
  s += ",\"units\":\"" + String(cfg.fahrenheit ? "f" : "c") + "\",\"speed\":" + cfg.speed + ",\"nf\":" + cfg.nightFrom + ",\"nt\":" + cfg.nightTo + ",\"nb\":" + cfg.nightBright;
  s += ",\"ma\":" + String(cfg.limitMa) + ",\"bright\":" + cfg.bright + ",\"fire\":" + cfg.fire + ",\"corner\":" + cfg.layout.corner + ",\"turn\":" + cfg.layout.turn;
  s += ",\"zig\":" + String(cfg.layout.zigzag ? "true" : "false") + ",\"rows\":" + (cfg.layout.byRows ? "true" : "false") + "}";
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "application/json", s);
}
ring::RGB colorArg(ring::RGB fallback) {
  String c = server.arg("color");
  if (c.startsWith("#")) c.remove(0, 1);
  if (c.length() != 6) return fallback;
  char* end;
  uint32_t v = strtoul(c.c_str(), &end, 16);
  return *end ? fallback : ring::hex(v);
}
// Saves a number setting if the link has it.
void numberArg(const char* name, int low, int high, int& value) {
  if (!server.hasArg(name) || !server.arg(name).length()) return;
  int v = constrain((int)server.arg(name).toInt(), low, high);
  if (v == value) return;
  value = v;
  store.putInt(name, v);
}
void handleSet() {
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
  numberArg("ma", 500, 3000, cfg.limitMa);
  numberArg("speed", 3, 20, cfg.speed);
  numberArg("fire", 0, 100, cfg.fire);
  if (server.hasArg("corner")) store.putUChar("corner", cfg.layout.corner = constrain((int)server.arg("corner").toInt(), 0, 3));
  if (server.hasArg("turn")) store.putUChar("turn", cfg.layout.turn = constrain((int)server.arg("turn").toInt(), 0, 31));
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
      xSemaphoreTake(lock, portMAX_DELAY);
      weather = Weather();
      wantedCity = city;
      xSemaphoreGive(lock);
    }
  }
  sendState();
}
void startServer() {
  server.on("/", [] { server.send(200, "text/html; charset=utf-8", PAGE); });
  server.on("/api/state", [] {
    // Until a town is set, the phone's time zone is used.
    if (!cfg.placed && server.hasArg("tz")) {
      int32_t offset = constrain((int)server.arg("tz").toInt(), -720, 840) * 60;
      if (offset != cfg.utcOffset) store.putInt("offset", cfg.utcOffset = offset);
    }
    sendState();
  });
  server.on("/api/ticker", [] { show(View()); sendState(); });
  server.on("/api/sign", [] {
    View v;
    v.mode = SIGN;
    v.text = server.arg("text").substring(0, 120);
    v.color = colorArg(v.color);
    String fx = server.arg("fx");
    v.fx = fx == "steady" ? ring::FX_STEADY : fx == "pulse" ? ring::FX_PULSE : ring::FX_SCROLL;
    if (v.text.length()) show(v);
    sendState();
  });
  server.on("/api/timer", [] { startTimer(constrain((int)server.arg("min").toInt(), 0, 99)); sendState(); });
  server.on("/api/lamp", [] {
    View v;
    v.mode = LAMP;
    String e = server.arg("effect");
    v.effect = e == "fire" ? ring::FIRE : e == "calm" ? ring::CALM : e == "blaze" ? ring::BLAZE : e == "rainbow" ? ring::RAINBOW : e == "plasma" ? ring::PLASMA : e == "solid" ? ring::SOLID : ring::WARM;
    v.color = colorArg(ring::hex(0xff8a2a));
    show(v);
    sendState();
  });
  server.on("/api/test", [] { View v; v.mode = TEST; show(v); sendState(); });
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
    store.putString("ssid", server.arg("ssid"));
    store.putString("pass", server.arg("pass"));
    server.send(200, "application/json", "{\"now\":\"Saved. The lamp is restarting. Join your own Wi-Fi, then open http://ringlamp.local\",\"online\":true}");
    delay(800);
    ESP.restart();
  });
  // While the lamp has its own network, every address leads to its page.
  server.onNotFound([] {
    if (!setupNetwork) { server.send(404, "text/plain", "Not found"); return; }
    server.sendHeader("Location", "http://" + WiFi.softAPIP().toString() + "/");
    server.send(302, "text/plain", "");
  });
  server.begin();
}

// ---- Wi-Fi ----
void openSetupNetwork() {
  if (setupNetwork) return;
  setupNetwork = true;
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(SETUP_WIFI, SETUP_PASS);
  dns.start(53, "*", WiFi.softAPIP());
  Serial.printf("Join the Wi-Fi %s with the password %s, then open http://%s\n", SETUP_WIFI, SETUP_PASS, WiFi.softAPIP().toString().c_str());
}
void keepWifi() {
  static bool wasOnline = false;
  bool online = WiFi.status() == WL_CONNECTED;
  uint32_t now = millis();
  if (online) {
    if (!wasOnline) {
      Serial.printf("Open http://%s.local or http://%s\n", HOST, WiFi.localIP().toString().c_str());
      MDNS.end();
      if (MDNS.begin(HOST)) MDNS.addService("http", "tcp", 80);
      if (setupNetwork) {
        dns.stop();
        WiFi.softAPdisconnect(true);
        WiFi.mode(WIFI_STA);
        setupNetwork = false;
      }
    }
    offlineSince = now;
  } else if (cfg.ssid.length()) {
    if (now - offlineSince > 40000) openSetupNetwork();
    // Trying again moves the radio about, so wait while someone is using the setup page.
    if (now - lastTry > 60000 && !(setupNetwork && WiFi.softAPgetStationNum())) {
      lastTry = now;
      WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
    }
  }
  wasOnline = online;
  if (setupNetwork) dns.processNextRequest();
}

void setup() {
  Serial.begin(115200);
  Serial.println("Ring lamp starting");
  lock = xSemaphoreCreateMutex();
  loadSettings();
  if (!rmtInit(DATA_PIN, RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_2, 10000000)) Serial.println("The panel's data pin could not be set up.");
  rmtSetEOT(DATA_PIN, 0);
  canvas.clear();
  showPanel(0);  // dark until there is something to show

  weather.lat = cfg.lat;
  weather.lon = cfg.lon;
  weather.placeFound = cfg.placed;
  if (cfg.city.length() && !cfg.placed) wantedCity = cfg.city;

  WiFi.setHostname(HOST);
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  lastTry = offlineSince = millis();
  if (cfg.ssid.length()) WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
  else openSetupNetwork();
  configTime(0, 0, "pool.ntp.org", "time.google.com");
  startServer();
  xTaskCreatePinnedToCore(weatherTask, "weather", 12288, nullptr, 1, nullptr, 0);
}

void loop() {
  static uint32_t last = 0;
  server.handleClient();
  keepWifi();
  if (millis() - last >= 16) {  // about 60 frames a second, so that fades look smooth
    last = millis();
    draw();
  }
  delay(1);
}
