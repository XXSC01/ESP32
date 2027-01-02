#include "serial_link.h"

void SerialLink::begin(uint32_t baud) {
    Serial.begin(baud);
    _buffer.reserve(128);
}

bool SerialLink::readCommand(String& command) {
    while (Serial.available() > 0) {
        const char ch = static_cast<char>(Serial.read());

        if (ch == '\n' || ch == '\r') {
            if (_buffer.length() > 0) {
                command = _buffer;
                _buffer = "";
                return true;
            }
            continue;
        }

        if (_buffer.length() < 128) {
            _buffer += ch;
        }
    }
    return false;
}

void SerialLink::printLine(const String& line) {
    Serial.println(line);
}

void SerialLink::publishTelemetry(uint32_t uptimeMs, const char* state,
                                   float angle, uint32_t count,
                                   float homeAngle, float dispenseAngle,
                                   bool busy) {
    String json = "{";
    json += "\"uptime_ms\":" + String(uptimeMs);
    json += ",\"state\":\"" + String(state) + "\"";
    json += ",\"angle\":" + String(angle, 1);
    json += ",\"count\":" + String(count);
    json += ",\"home_angle\":" + String(homeAngle, 1);
    json += ",\"dispense_angle\":" + String(dispenseAngle, 1);
    json += ",\"busy\":" + String(busy ? "true" : "false");
    json += "}";
    Serial.println(json);
}
