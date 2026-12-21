#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>

// Telemetry network layer: joins Wi-Fi and broadcasts a JSON packet with the
// latest internal temperature and light level on the configured UDP port.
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
    uint32_t lastReconnectMs_ = 0;

    void connect();
    void startServices();
    void ensureConnected();
    String telemetryJson(float tempC, int lightPct, bool fault) const;
};
