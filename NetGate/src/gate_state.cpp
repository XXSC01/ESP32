#include "gate_state.h"
#include "config.h"

#include <Preferences.h>

void GateModel::begin() {
    const uint8_t pins[NG_CHANNEL_COUNT] = {
        NG_PIN_RELAY_0, NG_PIN_RELAY_1, NG_PIN_RELAY_2, NG_PIN_RELAY_3
    };
    for (uint8_t i = 0; i < NG_CHANNEL_COUNT; ++i) {
        channels_[i].begin(pins[i], NG_RELAY_ACTIVE_LOW, i);
    }
    loadNvs();
}

void GateModel::update() {
    for (uint8_t i = 0; i < NG_CHANNEL_COUNT; ++i) {
        channels_[i].update();
    }
}

bool GateModel::setChannel(uint8_t index, const String& action,
                           uint32_t timedSeconds) {
    if (index >= NG_CHANNEL_COUNT) return false;

    RelayChannel& channel = channels_[index];
    if (action == "on") {
        channel.setOn(true, timedSeconds);
    } else if (action == "off") {
        channel.setOn(false, 0);
    } else if (action == "toggle") {
        channel.toggle();
    } else {
        return false;
    }
    saveNvs();
    return true;
}

void GateModel::allOff() {
    for (uint8_t i = 0; i < NG_CHANNEL_COUNT; ++i) {
        channels_[i].setOn(false, 0);
    }
    saveNvs();
}

String GateModel::toJson(const String& ip, int rssi) const {
    String payload = "{";
    payload += "\"device\":\"";
    payload += NG_DEVICE_NAME;
    payload += "\",";
    payload += "\"ip\":\"";
    payload += ip;
    payload += "\",";
    payload += "\"rssi\":";
    payload += String(rssi);
    payload += ",\"uptime_ms\":";
    payload += String(millis());
    payload += ",\"channels\":[";

    for (uint8_t i = 0; i < NG_CHANNEL_COUNT; ++i) {
        const RelayChannel& ch = channels_[i];
        if (i > 0) payload += ",";
        payload += "{\"id\":";
        payload += String(i);
        payload += ",\"on\":";
        payload += ch.isOn() ? "true" : "false";
        payload += ",\"remaining_ms\":";
        payload += String(ch.remainingMs());
        payload += "}";
    }
    payload += "]}";
    return payload;
}

void GateModel::loadNvs() {
    Preferences prefs;
    if (!prefs.begin(NG_NVS_NAMESPACE, true)) return;

    for (uint8_t i = 0; i < NG_CHANNEL_COUNT; ++i) {
        String key = "ch" + String(i);
        bool on = prefs.getBool(key.c_str(), false);
        channels_[i].restore(on);
    }
    prefs.end();
}

void GateModel::saveNvs() const {
    Preferences prefs;
    if (!prefs.begin(NG_NVS_NAMESPACE, false)) return;

    for (uint8_t i = 0; i < NG_CHANNEL_COUNT; ++i) {
        String key = "ch" + String(i);
        prefs.putBool(key.c_str(), channels_[i].isOn());
    }
    prefs.end();
}
