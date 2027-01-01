#include "serial_telemetry.h"

void SerialTelemetry::begin(unsigned long baud) {
    Serial.begin(baud);
    _rxBuffer.reserve(64);
}

void SerialTelemetry::publish(uint32_t uptimeMs, long raw, float weightG,
                              bool calibrated, bool stable, bool overload,
                              bool sensorOk, uint8_t unit, float smoothedG) {
    // 未校准时 weightG 无物理意义，输出 null，原始码单独给出。
    String json = "{";
    json += "\"uptime_ms\":" + String(uptimeMs);
    json += ",\"raw\":" + String(raw);
    json += ",\"weight_g\":";
    if (calibrated && sensorOk) {
        json += String(weightG, 2);
    } else {
        json += "null";
    }
    json += ",\"smooth_g\":";
    if (calibrated && sensorOk) {
        json += String(smoothedG, 2);
    } else {
        json += "null";
    }
    json += ",\"calibrated\":" + String(calibrated ? 1 : 0);
    json += ",\"stable\":" + String(stable ? 1 : 0);
    json += ",\"overload\":" + String(overload ? 1 : 0);
    json += ",\"sensor_ok\":" + String(sensorOk ? 1 : 0);
    json += ",\"unit\":\"" + String(unit == 1 ? "kg" : "g") + "\"";
    json += "}";
    Serial.println(json);
}

bool SerialTelemetry::pollCommand(String &command) {
    while (Serial.available() > 0) {
        char c = static_cast<char>(Serial.read());
        if (c == '\n' || c == '\r') {
            if (_rxBuffer.length() > 0) {
                command = _rxBuffer;
                command.trim();
                _rxBuffer = "";
                if (command.length() > 0) {
                    return true;
                }
            }
        } else if (_rxBuffer.length() < 64) {
            _rxBuffer += c;
        } else {
            _rxBuffer = "";  // 超长丢弃，防止缓冲膨胀
        }
    }
    return false;
}
