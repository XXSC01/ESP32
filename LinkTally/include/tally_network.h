#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiUdp.h>
#include "tally_state.h"

// Network side of the terminal: Wi-Fi association, an HTTP control API and
// UDP announcement / command channels. The remote Python tool drives the
// device through these channels; button presses are also broadcast out.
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
    uint32_t lastReconnectMs_ = 0;

    void connectWifi();
    void startServices();
    void ensureConnected();
    void registerRoutes();
    void handleRoot();
    void handleStatusJson();
    void handleSetState();
    void announce(bool force);
    void pollCommands();
    bool applyCommand(const String& payload);
    String statusJson() const;
};
