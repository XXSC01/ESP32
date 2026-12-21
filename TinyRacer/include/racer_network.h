#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include "robot_controller.h"

// Network layer: listens for teleop UDP commands and broadcasts telemetry
// packets on a second UDP port.
class RacerNetwork {
public:
    void begin(RobotController* ctrl);
    void loop();
    bool ready() const { return wifiReady_; }
    String ip() const;

private:
    RobotController* ctrl_ = nullptr;
    WiFiUDP cmdUdp_{};
    WiFiUDP teleUdp_{};
    bool wifiReady_ = false;
    uint32_t lastTxMs_ = 0;
    uint32_t lastReconnectMs_ = 0;

    void connect();
    void startServices();
    void ensureConnected();
    void pollCommands();
};
