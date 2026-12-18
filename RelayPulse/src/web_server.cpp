#include "web_server.h"
#include "config.h"
#include <SPIFFS.h>
#include <ArduinoJson.h>

void RelayWebServer::begin(RelayChannel channels[4], SettingsStore *store) {
    channels_ = channels;
    store_ = store;

    server_.on("/", HTTP_GET, [this]() { handleIndex(); });
    server_.on("/api/status", HTTP_GET, [this]() { handleStatus(); });
    server_.on("/api/config", HTTP_POST, [this]() { handleConfig(); });
    server_.on("/api/action", HTTP_POST, [this]() { handleAction(); });
    server_.begin();

    if (!SPIFFS.begin(true)) {
        Serial.println("[Web] SPIFFS mount failed; index page will be unavailable.");
    }
}

void RelayWebServer::handleIndex() {
    File file = SPIFFS.open("/index.html", "r");
    if (!file) {
        server_.send(500, "text/plain", "index.html missing");
        return;
    }
    server_.streamFile(file, "text/html");
    file.close();
}

void RelayWebServer::channelJson(RelayChannel &ch, uint8_t index, String &out) {
    const ChannelConfig &cfg = ch.config();
    out += "{\"id\":";
    out += index;
    out += ",\"state\":";
    switch (ch.state()) {
        case ChannelState::On: out += "ON"; break;
        case ChannelState::Off: out += "OFF"; break;
        case ChannelState::Done: out += "DONE"; break;
        default: out += "IDLE"; break;
    }
    out += "\",\"outputOn\":";
    out += ch.outputOn() ? "true" : "false";
    out += ",\"completedCycles\":";
    out += ch.completedCycles();
    out += ",\"remainingMs\":";
    out += ch.remainingMs();
    out += ",\"config\":{\"mode\":";
    out += static_cast<uint8_t>(cfg.mode);
    out += ",\"enabled\":";
    out += cfg.enabled ? "true" : "false";
    out += ",\"onMs\":";
    out += cfg.onMs;
    out += ",\"offMs\":";
    out += cfg.offMs;
    out += ",\"cycleCount\":";
    out += cfg.cycleCount;
    out += "}}";
}

void RelayWebServer::handleStatus() {
    String body = "{\"channels\":[";
    for (uint8_t i = 0; i < 4; i++) {
        if (i) body += ",";
        channelJson(channels_[i], i, body);
    }
    body += "]}";
    server_.send(200, "application/json", body);
}

void RelayWebServer::sendJson(bool ok, const char *message) {
    String body = "{\"ok\":";
    body += ok ? "true" : "false";
    if (message) {
        body += ",\"message\":\"";
        body += message;
        body += "\"";
    }
    body += "}";
    server_.send(ok ? 200 : 400, "application/json", body);
}

static bool readChannelId(JsonDocument &doc, uint8_t &id) {
    if (!doc.containsKey("id")) return false;
    int v = doc["id"] | -1;
    if (v < 0 || v > 3) return false;
    id = uint8_t(v);
    return true;
}

void RelayWebServer::handleConfig() {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, server_.arg("plain"));
    if (err) { sendJson(false, "invalid json"); return; }

    uint8_t id;
    if (!readChannelId(doc, id)) { sendJson(false, "bad channel id"); return; }

    ChannelConfig cfg = channels_[id].config();
    if (doc.containsKey("mode")) {
        uint8_t requestedMode = doc["mode"].as<uint8_t>();
        if (requestedMode > static_cast<uint8_t>(ChannelMode::Single)) {
            sendJson(false, "invalid mode");
            return;
        }
        cfg.mode = static_cast<ChannelMode>(requestedMode);
    }
    if (doc.containsKey("onMs")) cfg.onMs = max<uint32_t>(doc["onMs"].as<uint32_t>(), MIN_DURATION_MS);
    if (doc.containsKey("offMs")) cfg.offMs = max<uint32_t>(doc["offMs"].as<uint32_t>(), MIN_DURATION_MS);
    if (doc.containsKey("cycleCount")) cfg.cycleCount = doc["cycleCount"].as<uint32_t>();
    if (doc.containsKey("enabled")) cfg.enabled = doc["enabled"].as<bool>();
    channels_[id].applyConfig(cfg);
    if (store_) {
        store_->saveChannel(id, channels_[id]);
        store_->saveRuntime(id, channels_[id]);
    }
    sendJson(true);
}

void RelayWebServer::handleAction() {
    JsonDocument doc;
    DeserializationError err = deserializeJson(doc, server_.arg("plain"));
    if (err) { sendJson(false, "invalid json"); return; }

    uint8_t id;
    if (!readChannelId(doc, id)) { sendJson(false, "bad channel id"); return; }

    String action = doc["action"] | "";
    if (action == "start") channels_[id].startCycle();
    else if (action == "single") channels_[id].triggerSingle();
    else if (action == "stop") channels_[id].stop();
    else if (action == "on") channels_[id].setOutput(true);
    else if (action == "off") channels_[id].setOutput(false);
    else { sendJson(false, "unknown action"); return; }
    if (store_) {
        store_->saveChannel(id, channels_[id]);
        store_->saveRuntime(id, channels_[id]);
    }
    sendJson(true);
}

void RelayWebServer::handle() {
    server_.handleClient();
}
