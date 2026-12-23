#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WiFiUdp.h>
#include "bell_queue.h"
#include "bell_settings.h"

// Network side of the terminal: Wi-Fi association, an HTTP control API and
// UDP announcement / command channels. The remote Python tool drives the
// device through these channels; local button presses are also reflected in
// the broadcast status packets.
class BellNetwork {
public:
    void     begin(BellQueue* queue, BellSettings* settings);
    void     loop();
    String   statusJson() const;
    String   wifiIp() const;
    bool     wifiReady() const;

private:
    BellQueue*    queue_ = nullptr;
    BellSettings* settings_ = nullptr;
    WebServer     http_{};
    WiFiUDP       announceUdp_{};
    WiFiUDP       commandUdp_{};
    bool          wifiReady_ = false;
    uint32_t      lastAnnounceMs_ = 0;
    uint32_t      lastReconnectMs_ = 0;

    void     connectWifi();
    void     startServices();
    void     ensureConnected();
    void     registerRoutes();
    void     handleRoot();
    void     handleStatus();
    void     handleQueue();
    void     handleRing();
    void     handleAck();
    void     announce(bool force);
    void     pollCommands();
    bool     applyCommand(const String& payload);
};
