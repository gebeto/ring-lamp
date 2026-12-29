#include "weather.h"

#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include <WiFi.h>

#include "ring/json.h"
#include "settings.h"

namespace weather {
namespace {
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

bool lastPlaceFailed = false;  // main loop only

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
}  // namespace

void begin() {
  lock = xSemaphoreCreateMutex();
  weather.lat = cfg.lat;
  weather.lon = cfg.lon;
  weather.placeFound = cfg.placed;
  if (cfg.city.length() && !cfg.placed) wantedCity = cfg.city;
  xTaskCreatePinnedToCore(weatherTask, "weather", 12288, nullptr, 1, nullptr, 0);
}

void setCity(const String& city) {
  xSemaphoreTake(lock, portMAX_DELAY);
  weather = Weather();
  wantedCity = city;
  xSemaphoreGive(lock);
}

// Copies what the task found into the settings.
Snapshot read() {
  xSemaphoreTake(lock, portMAX_DELAY);
  Weather w = weather;
  xSemaphoreGive(lock);
  lastPlaceFailed = w.placeFailed;
  Preferences& store = settings::store();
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
  Snapshot s;
  s.known = w.known;
  s.temperature = w.temperature;
  s.code = w.code;
  return s;
}

bool placeFailed() { return lastPlaceFailed; }
}  // namespace weather
