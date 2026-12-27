#pragma once

#include <Arduino.h>
#include "config.h"
#include "relay_channel.h"

// Aggregate channel model. Owns the relay channels, applies control actions,
// persists the on/off state to NVS and renders the shared JSON status payload.
class GateModel {
public:
    void begin();
    void update();

    RelayChannel& channel(uint8_t index) { return channels_[index]; }
    uint8_t channelCount() const { return NG_CHANNEL_COUNT; }

    // action: "on" | "off" | "toggle". timedSeconds > 0 arms an auto-off
    // countdown for the "on" action. Returns false when the index or action
    // is invalid.
    bool setChannel(uint8_t index, const String& action, uint32_t timedSeconds);
    void allOff();

    String toJson(const String& ip, int rssi) const;

private:
    void loadNvs();
    void saveNvs() const;

    RelayChannel channels_[NG_CHANNEL_COUNT];
};
