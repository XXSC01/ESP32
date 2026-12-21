#include "tally_network.h"
#include "config.h"

void TallyNetwork::begin(TallyModel* model) {
    model_ = model;
    connectWifi();

    if (wifiReady_) {
        startServices();
    }
}

void TallyNetwork::startServices() {
    http_.begin(LT_HTTP_PORT);
    registerRoutes();
    announceUdp_.begin(0);
    commandUdp_.begin(LT_UDP_COMMAND_PORT);
    Serial.printf("[LinkTally] HTTP on port %d, UDP commands on %d\n",
                   LT_HTTP_PORT, LT_UDP_COMMAND_PORT);
}

void TallyNetwork::ensureConnected() {
    if (wifiReady_) {
        // A dropped association after a successful boot must be recovered.
        if (WiFi.status() == WL_CONNECTED) return;
        wifiReady_ = false;
    }
    if (WiFi.status() == WL_CONNECTED) {
        wifiReady_ = true;
        startServices();
        Serial.printf("[LinkTally] reconnected, IP=%s RSSI=%d\n",
                       WiFi.localIP().toString().c_str(), WiFi.RSSI());
        return;
    }
    uint32_t now = millis();
    if (now - lastReconnectMs_ < LT_RECONNECT_INTERVAL_MS) return;
    lastReconnectMs_ = now;
    WiFi.mode(WIFI_STA);
    WiFi.begin(LT_WIFI_SSID, LT_WIFI_PASSWORD);
    // Non-blocking: the status is checked on the next loop iteration.
}

void TallyNetwork::connectWifi() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(LT_WIFI_SSID, LT_WIFI_PASSWORD);
    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
        delay(250);
        Serial.print(".");
    }
    if (WiFi.status() == WL_CONNECTED) {
        wifiReady_ = true;
        Serial.printf("\n[LinkTally] connected, IP=%s RSSI=%d\n",
                       WiFi.localIP().toString().c_str(), WiFi.RSSI());
    } else {
        wifiReady_ = false;
        Serial.println("\n[LinkTally] Wi-Fi not connected; continuing offline");
    }
}

void TallyNetwork::registerRoutes() {
    http_.on("/", HTTP_GET, [this]() { handleRoot(); });
    http_.on("/status", HTTP_GET, [this]() { handleStatusJson(); });
    http_.on("/state", HTTP_POST, [this]() { handleSetState(); });
    http_.on("/state", HTTP_GET, [this]() { handleSetState(); });
}

String TallyNetwork::statusJson() const {
    if (!model_) return "{\"error\":\"no-model\"}";
    return model_->toJsonPayload(LT_DEVICE_NAME,
                                 wifiReady_ ? WiFi.localIP().toString() : "0.0.0.0",
                                 wifiReady_ ? WiFi.RSSI() : 0);
}

void TallyNetwork::handleRoot() {
    String html = "<!doctype html><meta charset='utf-8'><title>LinkTally</title>"
                  "<meta http-equiv='refresh' content='3'>"
                  "<body style='font-family:sans-serif;padding:2rem'>"
                  "<h1>LinkTally terminal</h1><pre id='s'>";
    html += statusJson();
    html += "</pre><p>POST /state?state=busy|available|away|offline</p></body>";
    http_.send(200, "text/html; charset=utf-8", html);
}

void TallyNetwork::handleStatusJson() {
    http_.send(200, "application/json", statusJson());
}

void TallyNetwork::handleSetState() {
    String stateName;
    if (http_.hasArg("state")) {
        stateName = http_.arg("state");
    } else {
        String body = http_.arg("plain");
        int q = body.indexOf("state=");
        if (q >= 0) stateName = body.substring(q + 6);
    }
    bool ok = model_ && model_->setState(stateName);
    String reply = "{\"ok\":";
    reply += ok ? "true" : "false";
    reply += ",\"state\":\"";
    reply += ok ? model_->symbol() : "unknown";
    reply += "\"}";
    http_.send(ok ? 200 : 400, "application/json", reply);
    if (ok) announce(true);
}

bool TallyNetwork::applyCommand(const String& payload) {
    String stateName;
    int q = payload.indexOf("state=");
    if (q >= 0) {
        stateName = payload.substring(q + 6);
        int end = stateName.length();
        for (int i = 0; i < stateName.length(); ++i) {
            char c = stateName[i];
            if (c == ' ' || c == '\r' || c == '\n' || c == '&') { end = i; break; }
        }
        stateName = stateName.substring(0, end);
    } else {
        int a = payload.indexOf("\"state\"");
        if (a >= 0) {
            int c1 = payload.indexOf(':', a);
            int q1 = payload.indexOf('"', c1 + 1);
            int q2 = payload.indexOf('"', q1 + 1);
            if (q1 >= 0 && q2 > q1) stateName = payload.substring(q1 + 1, q2);
        }
    }
    return model_ && model_->setState(stateName);
}

void TallyNetwork::announce(bool force) {
    if (!wifiReady_) return;
    uint32_t now = millis();
    if (!force && now - lastAnnounceMs_ < LT_ANNOUNCE_INTERVAL_MS) return;
    lastAnnounceMs_ = now;

    String body = statusJson();
    announceUdp_.beginPacket(IPAddress(255, 255, 255, 255), LT_UDP_ANNOUNCE_PORT);
    announceUdp_.print(body);
    announceUdp_.endPacket();
}

void TallyNetwork::pollCommands() {
    if (!wifiReady_) return;
    int len = commandUdp_.parsePacket();
    if (len <= 0) return;
    // Read only the bytes already in the packet buffer; readStringUntil would
    // block up to the default timeout when the sender omits the newline.
    String payload;
    while (commandUdp_.available()) {
        payload += static_cast<char>(commandUdp_.read());
    }
    payload.trim();
    bool ok = applyCommand(payload);
    // Reply to the sender so a remote tool can confirm the applied state.
    IPAddress sender = commandUdp_.remoteIP();
    uint16_t senderPort = commandUdp_.remotePort();
    commandUdp_.beginPacket(sender, senderPort);
    commandUdp_.print(statusJson());
    commandUdp_.endPacket();
    Serial.printf("[LinkTally] UDP command applied=%d payload=%s\n", ok, payload.c_str());
}

void TallyNetwork::loop() {
    ensureConnected();
    if (!wifiReady_) return;
    http_.handleClient();
    pollCommands();
    announce(false);
}
