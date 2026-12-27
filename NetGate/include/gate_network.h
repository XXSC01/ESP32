#pragma once

#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiUdp.h>

#include "gate_state.h"

// Wi-Fi association, the HTTP control panel / JSON API and the UDP
// announcement / command channels. Reconnects a dropped association without
// blocking the firmware loop.
class GateNetwork {
public:
    void begin(GateModel* model);
    void loop();
    bool wifiReady() const { return wifiReady_; }

private:
    GateModel* model_ = nullptr;
    WebServer http_{NG_HTTP_PORT};
    WiFiUDP announceUdp_;
    WiFiUDP commandUdp_;

    bool wifiReady_ = false;
    uint32_t lastReconnectMs_ = 0;
    uint32_t lastAnnounceMs_ = 0;

    void connectWifi();
    void ensureConnected();
    void startServices();
    void registerRoutes();

    void handleRoot();
    void handleStatusJson();
    void handleChannelCommand();
    void handleAllOff();

    String statusJson() const;
    void announce(bool force);
    void pollCommands();
    bool applyCommand(const String& payload);
};
