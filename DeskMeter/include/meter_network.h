#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

class MeterNetwork {
public:
    void begin();
    void loop(float tempC, int lightPct, bool fault);
    bool ready() const { return wifiReady_; }
    String ip() const;

private:
    WiFiUDP udp_{};
    bool wifiReady_ = false;
    uint32_t lastTxMs_ = 0;

    void connect();
    String telemetryJson(float tempC, int lightPct, bool fault) const;
};
