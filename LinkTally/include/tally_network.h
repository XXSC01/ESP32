#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiUdp.h>
#include "tally_state.h"

class TallyNetwork {
public:
    void begin(TallyModel* model);
    void loop();

private:
    TallyModel* model_ = nullptr;
    WebServer http_{};
    WiFiUDP announceUdp_{};
    WiFiUDP commandUdp_{};
    bool wifiReady_ = false;
    uint32_t lastAnnounceMs_ = 0;

    void connectWifi();
    void registerRoutes();
    void handleRoot();
    void handleStatusJson();
    void handleSetState();
    void announce(bool force);
    void pollCommands();
    bool applyCommand(const String& payload);
    String statusJson() const;
};
