#include "wifi_link.h"

#include <Arduino.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <WiFi.h>

#include "config.h"
#include "settings.h"

namespace wifi {
namespace {
DNSServer dns;
bool setupNetwork = false;
uint32_t offlineSince = 0, lastTry = 0;

void openSetupNetwork() {
  if (setupNetwork) return;
  setupNetwork = true;
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP(SETUP_WIFI, SETUP_PASS);
  dns.start(53, "*", WiFi.softAPIP());
  Serial.printf("Join the Wi-Fi %s with the password %s, then open http://%s\n", SETUP_WIFI, SETUP_PASS, WiFi.softAPIP().toString().c_str());
}
}  // namespace

void begin() {
  WiFi.setHostname(HOST);
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  lastTry = offlineSince = millis();
  if (cfg.ssid.length()) WiFi.begin(cfg.ssid.c_str(), cfg.pass.c_str());
  else openSetupNetwork();
  configTime(0, 0, "pool.ntp.org", "time.google.com");
}

void keep() {
  static bool wasOnline = false;
  bool online = WiFi.status() == WL_CONNECTED;
  uint32_t now = millis();
  if (online) {
    if (!wasOnline) {
      Serial.printf("Open http://%s.local or http://%s\n", HOST, WiFi.localIP().toString().c_str());
      Serial.printf("Free heap: %u bytes\n", (unsigned)ESP.getFreeHeap());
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

bool setupActive() { return setupNetwork; }
bool online() { return WiFi.status() == WL_CONNECTED; }
}  // namespace wifi
