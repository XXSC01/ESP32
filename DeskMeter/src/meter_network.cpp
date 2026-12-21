#include "meter_network.h"
#include "config.h"

void MeterNetwork::begin() {
    connect();
    if (wifiReady_) {
        udp_.begin(0);
        Serial.printf("[DeskMeter] telemetry UDP port %d\n", DM_UDP_PORT);
    }
}

void MeterNetwork::connect() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(DM_WIFI_SSID, DM_WIFI_PASSWORD);
    uint32_t start = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
        delay(250);
    }
    wifiReady_ = WiFi.status() == WL_CONNECTED;
    if (wifiReady_) {
        Serial.printf("[DeskMeter] IP=%s RSSI=%d\n",
                      WiFi.localIP().toString().c_str(), WiFi.RSSI());
    } else {
        Serial.println("[DeskMeter] Wi-Fi not connected; continuing offline");
    }
}

String MeterNetwork::ip() const {
    return wifiReady_ ? WiFi.localIP().toString() : String("0.0.0.0");
}

String MeterNetwork::telemetryJson(float tempC, int lightPct, bool fault) const {
    String json;
    json.reserve(152);
    json = "{\"device\":\"";
    json += DM_DEVICE_NAME;
    json += "\",\"ip\":\"";
    json += ip();
    json += "\",\"fault\":";
    json += fault ? "true" : "false";
    json += ",\"temp_c\":";
    json += String(tempC, 1);
    json += ",\"light_pct\":";
    json += lightPct;
    json += ",\"uptime_ms\":";
    json += millis();
    json += "}";
    return json;
}

void MeterNetwork::loop(float tempC, int lightPct, bool fault) {
    if (!wifiReady_) return;
    uint32_t now = millis();
    if (now - lastTxMs_ < DM_TELEMETRY_INTERVAL_MS) return;
    lastTxMs_ = now;

    String body = telemetryJson(tempC, lightPct, fault);
    udp_.beginPacket(IPAddress(255, 255, 255, 255), DM_UDP_PORT);
    udp_.print(body);
    udp_.endPacket();
}
