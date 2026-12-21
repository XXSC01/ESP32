#include "tally_state.h"
#include "config.h"

void TallyModel::begin() {
    state = TallyState::Available;
    presses = 0;
    lastChangeMs = millis();
}

TallyState TallyModel::next() const {
    uint8_t n = static_cast<uint8_t>(state);
    return static_cast<TallyState>((n + 1) % 4);
}

void TallyModel::cycle() {
    setState(symbolOf(next()));
}

bool TallyModel::setState(const String& name) {
    TallyState s;
    if (!nameToState(name, s)) return false;
    state = s;
    lastChangeMs = millis();
    return true;
}

const char* TallyModel::label() const {
    switch (state) {
        case TallyState::Available: return "Available";
        case TallyState::Busy:      return "Busy";
        case TallyState::Away:       return "Away";
        case TallyState::Offline:    return "Offline";
    }
    return "Unknown";
}

const char* TallyModel::symbol() const {
    return symbolOf(state);
}

const char* TallyModel::symbolOf(TallyState s) {
    switch (s) {
        case TallyState::Available: return "available";
        case TallyState::Busy:      return "busy";
        case TallyState::Away:       return "away";
        case TallyState::Offline:    return "offline";
    }
    return "unknown";
}

bool TallyModel::nameToState(const String& name, TallyState& out) {
    String n = name;
    n.toLowerCase();
    if (n == "available" || n == "free" || n == "ok")      { out = TallyState::Available; return true; }
    if (n == "busy" || n == "occupied" || n == "dnd")     { out = TallyState::Busy;      return true; }
    if (n == "away" || n == "break" || n == "lunch")        { out = TallyState::Away;      return true; }
    if (n == "offline" || n == "absent" || n == "off")     { out = TallyState::Offline;    return true; }
    return false;
}

String TallyModel::toJsonPayload(const String& device, const String& ip, int rssi) const {
    String json;
    json.reserve(192);
    json = "{\"device\":\"";
    json += device;
    json += "\",\"ip\":\"";
    json += ip;
    json += "\",\"state\":\"";
    json += symbol();
    json += "\",\"label\":\"";
    json += label();
    json += "\",\"presses\":";
    json += presses;
    json += ",\"uptime_ms\":";
    json += millis();
    json += ",\"rssi\":";
    json += rssi;
    json += "}";
    return json;
}
