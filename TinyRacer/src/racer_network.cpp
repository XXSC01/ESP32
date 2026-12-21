#include "racer_network.h"
#include "config.h"

void RacerNetwork::begin(RobotController* ctrl) {
    ctrl_ = ctrl;
    connect();
    if (wifiReady_) {
        cmdUdp_.begin(TR_UDP_COMMAND_PORT);
        teleUdp_.begin(0);
        Serial.printf("[TinyRacer] commands UDP %d, telemetry UDP %d\n",
                       TR_UDP_COMMAND_PORT, TR_UDP_TELEMETRY_PORT);
    }
}

void RacerNetwork::connect() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(TR_WIFI_SSID, TR_WIFI_PASSWORD);
    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
        delay(250);
    }
    wifiReady_ = WiFi.status() == WL_CONNECTED;
    if (wifiReady_) {
        Serial.printf("[TinyRacer] IP=%s RSSI=%d\n",
                      WiFi.localIP().toString().c_str(), WiFi.RSSI());
    } else {
        Serial.println("[TinyRacer] Wi-Fi not connected; continuing offline");
    }
}

String RacerNetwork::ip() const {
    return wifiReady_ ? WiFi.localIP().toString() : String("0.0.0.0");
}

void RacerNetwork::pollCommands() {
    int len = cmdUdp_.parsePacket();
    if (len <= 0) return;
    String payload = cmdUdp_.readStringUntil('\n');
    if (ctrl_) ctrl_->handleCommand(payload);

    IPAddress sender = cmdUdp_.remoteIP();
    uint16_t senderPort = cmdUdp_.remotePort();
    cmdUdp_.beginPacket(sender, senderPort);
    cmdUdp_.print(ctrl_->telemetryJson(ip()));
    cmdUdp_.endPacket();
    Serial.printf("[TinyRacer] command: %s\n", payload.c_str());
}

void RacerNetwork::loop() {
    if (!wifiReady_) return;
    pollCommands();

    uint32_t now = millis();
    if (now - lastTxMs_ < TR_TELEMETRY_INTERVAL_MS) return;
    lastTxMs_ = now;

    teleUdp_.beginPacket(IPAddress(255, 255, 255, 255), TR_UDP_TELEMETRY_PORT);
    teleUdp_.print(ctrl_->telemetryJson(ip()));
    teleUdp_.endPacket();
}
