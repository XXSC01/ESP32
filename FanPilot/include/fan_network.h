#pragma once

#include <Arduino.h>
#include <WebServer.h>
#include <WiFiUdp.h>

class FanController;
class NtcSensor;
class Tachometer;

// LAN interface: Wi-Fi STA with non-blocking reconnect, a built-in web panel,
// JSON HTTP API and UDP broadcast / command channel. All timing is driven by
// millis() in update(); no blocking delays are used.
class FanNetwork {
public:
    FanNetwork(FanController& fan, NtcSensor& sensor, Tachometer& tach);

    void begin();
    void update(uint32_t nowMs);

    bool wifiConnected() const;
    String ip() const { return ip_; }
    int rssi() const { return rssi_; }
    String statusJson() const;

private:
    FanController& fan_;
    NtcSensor& sensor_;
    Tachometer& tach_;
    WebServer server_;
    WiFiUDP udp_;

    String ip_ = "0.0.0.0";
    int rssi_ = 0;
    uint32_t lastWifiTryMs_ = 0;
    uint32_t lastBroadcastMs_ = 0;

    void handleRoot();
    void handleStatus();
    void handleControl();

    bool applyPair(const String& key, const String& value);
    void handleUdp(uint32_t nowMs);
    void broadcastStatus();

    static String extractJsonString(const String& body, const char* key);
    static String extractJsonNumber(const String& body, const char* key);
    static bool isNumericValue(const String& value);
};
