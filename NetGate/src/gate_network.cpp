#include "gate_network.h"
#include "config.h"

static bool digitAt(char c) { return c >= '0' && c <= '9'; }

void GateNetwork::begin(GateModel* model) {
    model_ = model;
    connectWifi();
    if (wifiReady_) {
        startServices();
    }
}

void GateNetwork::startServices() {
    http_.begin(NG_HTTP_PORT);
    registerRoutes();

    announceUdp_.begin(0);
    commandUdp_.begin(NG_UDP_COMMAND_PORT);
    Serial.printf("[NetGate] HTTP on port %d, UDP commands on %d, announcements on %d\n",
                  NG_HTTP_PORT, NG_UDP_COMMAND_PORT, NG_UDP_ANNOUNCE_PORT);
}

void GateNetwork::connectWifi() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(NG_WIFI_SSID, NG_WIFI_PASSWORD);

    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED &&
           millis() - start < NG_WIFI_BOOT_TIMEOUT_MS) {
        delay(250);
        Serial.print(".");
    }

    if (WiFi.status() == WL_CONNECTED) {
        wifiReady_ = true;
        Serial.printf("\n[NetGate] connected, IP=%s RSSI=%d\n",
                      WiFi.localIP().toString().c_str(), WiFi.RSSI());
    } else {
        wifiReady_ = false;
        Serial.println("\n[NetGate] Wi-Fi not connected; continuing offline");
    }
}

void GateNetwork::ensureConnected() {
    if (wifiReady_) {
        if (WiFi.status() == WL_CONNECTED) return;
        wifiReady_ = false;
    }
    if (WiFi.status() == WL_CONNECTED) {
        wifiReady_ = true;
        startServices();
        Serial.printf("[NetGate] reconnected, IP=%s RSSI=%d\n",
                      WiFi.localIP().toString().c_str(), WiFi.RSSI());
        return;
    }
    uint32_t now = millis();
    if (now - lastReconnectMs_ < NG_RECONNECT_INTERVAL_MS) return;
    lastReconnectMs_ = now;
    WiFi.mode(WIFI_STA);
    WiFi.begin(NG_WIFI_SSID, NG_WIFI_PASSWORD);
}

void GateNetwork::registerRoutes() {
    http_.on("/", HTTP_GET, [this]() { handleRoot(); });
    http_.on("/status", HTTP_GET, [this]() { handleStatusJson(); });
    http_.on("/channel", HTTP_POST, [this]() { handleChannelCommand(); });
    http_.on("/channel", HTTP_GET, [this]() { handleChannelCommand(); });
    http_.on("/alloff", HTTP_POST, [this]() { handleAllOff(); });
    http_.on("/alloff", HTTP_GET, [this]() { handleAllOff(); });
}

String GateNetwork::statusJson() const {
    if (!model_) return "{\"error\":\"no-model\"}";
    String ip = wifiReady_ ? WiFi.localIP().toString() : "0.0.0.0";
    int rssi = wifiReady_ ? WiFi.RSSI() : 0;
    return model_->toJson(ip, rssi);
}

void GateNetwork::handleRoot() {
    String html = "<!doctype html><meta charset='utf-8'><title>NetGate</title>";
    html += "<meta http-equiv='refresh' content='3'>";
    html += "<body style='font-family:sans-serif;padding:2rem'>";
    html += "<h1>NetGate relay gate</h1><pre id='s'>";
    html += statusJson();
    html += "</pre><div id='c'></div><script>";
    html += "const d=JSON.parse(document.getElementById('s').textContent);";
    html += "const box=document.getElementById('c');";
    html += "d.channels.forEach(function(c){";
    html += "const row=document.createElement('p');";
    html += "const note=c.on?'ON':'OFF';";
    html += "const timer=c.remaining_ms?' ('+Math.ceil(c.remaining_ms/1000)+'s)':'';";
    html += "row.textContent='Channel '+c.id+' '+note+timer+'  ';";
    html += "['on','off','toggle'].forEach(function(a){";
    html += "const b=document.createElement('button');b.textContent=a;";
    html += "b.onclick=function(){fetch('/channel?n='+c.id+'&action='+a);};";
    html += "row.appendChild(b);});";
    html += "box.appendChild(row);});";
    html += "const all=document.createElement('button');";
    html += "all.textContent='All off';";
    html += "all.onclick=function(){fetch('/alloff');};";
    html += "box.appendChild(all);";
    html += "</script></body>";
    http_.send(200, "text/html; charset=utf-8", html);
}

void GateNetwork::handleStatusJson() {
    http_.send(200, "application/json", statusJson());
}

void GateNetwork::handleChannelCommand() {
    String nArg = http_.arg("n");
    String action = http_.arg("action");
    String secArg = http_.arg("seconds");

    uint8_t index = (uint8_t)nArg.toInt();
    uint32_t seconds = (uint32_t)secArg.toInt();

    bool ok = model_ && model_->setChannel(index, action, seconds);
    String reply = "{\"ok\":";
    reply += ok ? "true" : "false";
    reply += "}";
    http_.send(ok ? 200 : 400, "application/json", reply);
    if (ok) announce(true);
}

void GateNetwork::handleAllOff() {
    if (model_) model_->allOff();
    http_.send(200, "application/json", "{\"ok\":true}");
    announce(true);
}

void GateNetwork::announce(bool force) {
    if (!wifiReady_) return;

    uint32_t now = millis();
    if (!force && now - lastAnnounceMs_ < NG_ANNOUNCE_INTERVAL_MS) return;
    lastAnnounceMs_ = now;

    announceUdp_.beginPacket(IPAddress(255, 255, 255, 255),
                             NG_UDP_ANNOUNCE_PORT);
    announceUdp_.print(statusJson());
    announceUdp_.endPacket();
}

void GateNetwork::pollCommands() {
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

    Serial.printf("[NetGate] UDP command applied=%d payload=%s\n",
                  ok, payload.c_str());
}

bool GateNetwork::applyCommand(const String& payload) {
    if (!model_) return false;

    if (payload == "alloff") {
        model_->allOff();
        return true;
    }

    String action;
    String channelArg;
    String secondsArg;

    if (payload.indexOf("\"action\"") >= 0) {
        int a = payload.indexOf("\"action\"");
        int c1 = payload.indexOf(':', a);
        int q1 = payload.indexOf('"', c1 + 1);
        int q2 = payload.indexOf('"', q1 + 1);
        if (q1 >= 0 && q2 > q1) action = payload.substring(q1 + 1, q2);

        int b = payload.indexOf("\"channel\"");
        if (b >= 0) {
            int c2 = payload.indexOf(':', b);
            int start = c2 + 1;
            while (start < payload.length() && payload[start] == ' ') ++start;
            int end = start;
            while (end < payload.length() && digitAt(payload[end])) ++end;
            channelArg = payload.substring(start, end);
        }

        int s = payload.indexOf("\"seconds\"");
        if (s >= 0) {
            int c3 = payload.indexOf(':', s);
            int start = c3 + 1;
            while (start < payload.length() && payload[start] == ' ') ++start;
            int end = start;
            while (end < payload.length() && digitAt(payload[end])) ++end;
            secondsArg = payload.substring(start, end);
        }
    } else {
        int sp = payload.indexOf(' ');
        action = payload.substring(0, sp);
        channelArg = sp >= 0 ? payload.substring(sp + 1) : "";
        int sp2 = channelArg.indexOf(' ');
        if (sp2 >= 0) {
            secondsArg = channelArg.substring(sp2 + 1);
            channelArg = channelArg.substring(0, sp2);
        }
    }

    uint8_t index = (uint8_t)channelArg.toInt();
    uint32_t seconds = (uint32_t)secondsArg.toInt();
    return model_->setChannel(index, action, seconds);
}

void GateNetwork::loop() {
    ensureConnected();
    if (!wifiReady_) return;
    http_.handleClient();
    pollCommands();
    announce(false);
}
