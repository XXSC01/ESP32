#include "bell_network.h"
#include "config.h"

static String pairValue(const String& s, const String& key) {
    String needle = key + "=";
    int i = s.indexOf(needle);
    if (i < 0) return "";
    int start = i + needle.length();
    int end = s.indexOf(' ', start);
    if (end < 0) end = s.length();
    return s.substring(start, end);
}

void BellNetwork::begin(BellQueue* queue, BellSettings* settings) {
    queue_ = queue;
    settings_ = settings;
    connectWifi();
    if (wifiReady_) startServices();
}

void BellNetwork::startServices() {
    http_.begin(CB_HTTP_PORT);
    registerRoutes();
    announceUdp_.begin(0);
    commandUdp_.begin(CB_UDP_COMMAND_PORT);
    Serial.printf("[CallBell] HTTP on port %d, UDP commands on %d\n",
                   CB_HTTP_PORT, CB_UDP_COMMAND_PORT);
}

void BellNetwork::connectWifi() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(CB_WIFI_SSID, CB_WIFI_PASSWORD);
    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
        delay(250);
        Serial.print(".");
    }
    if (WiFi.status() == WL_CONNECTED) {
        wifiReady_ = true;
        Serial.printf("\n[CallBell] connected, IP=%s RSSI=%d\n",
                      WiFi.localIP().toString().c_str(), WiFi.RSSI());
    } else {
        wifiReady_ = false;
        Serial.println("\n[CallBell] Wi-Fi not connected; continuing offline");
    }
}

void BellNetwork::ensureConnected() {
    if (wifiReady_) {
        if (WiFi.status() == WL_CONNECTED) return;
        wifiReady_ = false;
    }
    if (WiFi.status() == WL_CONNECTED) {
        wifiReady_ = true;
        startServices();
        Serial.printf("[CallBell] reconnected, IP=%s RSSI=%d\n",
                       WiFi.localIP().toString().c_str(), WiFi.RSSI());
        return;
    }
    uint32_t now = millis();
    if (now - lastReconnectMs_ < CB_RECONNECT_INTERVAL_MS) return;
    lastReconnectMs_ = now;
    WiFi.mode(WIFI_STA);
    WiFi.begin(CB_WIFI_SSID, CB_WIFI_PASSWORD);
}

void BellNetwork::registerRoutes() {
    http_.on("/",       HTTP_GET,  [this]() { handleRoot(); });
    http_.on("/status", HTTP_GET,  [this]() { handleStatus(); });
    http_.on("/queue",  HTTP_GET,  [this]() { handleQueue(); });
    http_.on("/bell",   HTTP_POST, [this]() { handleRing(); });
    http_.on("/bell",   HTTP_GET,  [this]() { handleRing(); });
    http_.on("/ack",    HTTP_POST, [this]() { handleAck(); });
    http_.on("/ack",    HTTP_GET,  [this]() { handleAck(); });
}

String BellNetwork::statusJson() const {
    String ip = wifiReady_ ? WiFi.localIP().toString() : String("0.0.0.0");
    int rssi = wifiReady_ ? WiFi.RSSI() : 0;
    String out = "{";
    out += "\"device\":\"" + settings_->deviceName() + "\"";
    out += ",\"ip\":\"" + ip + "\"";
    out += ",\"rssi\":" + String(rssi);
    out += ",\"uptime_ms\":" + String(millis());
    out += ",\"muted\":" + String(settings_->muted() ? "true" : "false");
    out += "," + queue_->queueStatusJson();
    out += "}";
    return out;
}

String BellNetwork::wifiIp() const {
    return wifiReady_ ? WiFi.localIP().toString() : String("0.0.0.0");
}

bool BellNetwork::wifiReady() const { return wifiReady_; }

void BellNetwork::handleRoot() {
    String html = "<!doctype html><meta charset='utf-8'><title>CallBell</title>"
                  "<meta http-equiv='refresh' content='3'>"
                  "<body style='font-family:sans-serif;padding:2rem'>"
                  "<h1>CallBell terminal</h1><pre id='s'>";
    html += statusJson();
    html += "</pre><p>GET /status &middot; GET /queue &middot; "
            "POST /bell?source=desk&amp;text=help &middot; POST /ack?seq=1</p></body>";
    http_.send(200, "text/html; charset=utf-8", html);
}

void BellNetwork::handleStatus() {
    http_.send(200, "application/json", statusJson());
}

void BellNetwork::handleQueue() {
    http_.send(200, "application/json", queue_->queueJson());
}

void BellNetwork::handleRing() {
    String source = http_.arg("source");
    String text = http_.arg("text");
    uint32_t seq = queue_->enqueue(source, text);
    bool ok = seq != 0;
    if (ok) settings_->saveSeq(seq);
    String reply = "{\"ok\":";
    reply += ok ? "true" : "false";
    reply += ",\"seq\":";
    reply += String(ok ? seq : 0);
    reply += "}";
    http_.send(ok ? 200 : 507, "application/json", reply);
    if (ok) announce(true);
}

void BellNetwork::handleAck() {
    bool ok = false;
    uint32_t seq = 0;
    if (http_.hasArg("seq") && http_.arg("seq").length() > 0) {
        seq = http_.arg("seq").toInt();
        ok = queue_->acknowledgeBySeq(seq);
    } else {
        const BellItem* it = queue_->current();
        seq = it ? it->seq : 0;
        ok = queue_->acknowledgeCurrent();
    }
    String reply = "{\"ok\":";
    reply += ok ? "true" : "false";
    reply += ",\"seq\":";
    reply += String(ok ? seq : 0);
    reply += "}";
    http_.send(ok ? 200 : 404, "application/json", reply);
    if (ok) announce(true);
}

void BellNetwork::announce(bool force) {
    if (!wifiReady_) return;
    uint32_t now = millis();
    if (!force && now - lastAnnounceMs_ < CB_ANNOUNCE_INTERVAL_MS) return;
    lastAnnounceMs_ = now;

    String body = statusJson();
    announceUdp_.beginPacket(IPAddress(255, 255, 255, 255), CB_UDP_ANNOUNCE_PORT);
    announceUdp_.print(body);
    announceUdp_.endPacket();
}

void BellNetwork::pollCommands() {
    if (!wifiReady_) return;
    int len = commandUdp_.parsePacket();
    if (len <= 0) return;

    String payload;
    while (commandUdp_.available()) {
        payload += static_cast<char>(commandUdp_.read());
    }
    payload.trim();
    bool ok = applyCommand(payload);

    IPAddress sender = commandUdp_.remoteIP();
    uint16_t senderPort = commandUdp_.remotePort();
    commandUdp_.beginPacket(sender, senderPort);
    commandUdp_.print(statusJson());
    commandUdp_.endPacket();
    Serial.printf("[CallBell] UDP command applied=%d payload=%s\n", ok, payload.c_str());
}

bool BellNetwork::applyCommand(const String& payload) {
    String p = payload;
    p.trim();
    int space = p.indexOf(' ');
    String cmd = space < 0 ? p : p.substring(0, space);

    if (cmd == "bell") {
        String source = pairValue(p, "source");
        String text = pairValue(p, "text");
        uint32_t seq = queue_->enqueue(source, text);
        if (seq) settings_->saveSeq(seq);
        return seq != 0;
    }
    if (cmd == "ack") {
        String seqStr = pairValue(p, "seq");
        if (seqStr.length() > 0) return queue_->acknowledgeBySeq(seqStr.toInt());
        return queue_->acknowledgeCurrent();
    }
    if (cmd == "mute") {
        bool on = p.indexOf("off") < 0 && p.indexOf("on") >= 0;
        settings_->setMuted(on);
        return true;
    }
    return false;
}

void BellNetwork::loop() {
    ensureConnected();
    if (!wifiReady_) return;
    http_.handleClient();
    pollCommands();
    announce(false);
}
