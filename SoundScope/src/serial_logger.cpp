#include "serial_logger.h"
#include "config.h"

void SerialLogger::begin() {
    Serial.begin(115200);
}

void SerialLogger::emit(const LevelState &state, uint32_t nowMs) {
    Serial.print("{\"device\":\"");
    Serial.print(DEVICE_ID);
    Serial.print("\",\"uptime_ms\":");
    Serial.print(nowMs);
    Serial.print(",\"level\":");
    Serial.print(state.level, 1);
    Serial.print(",\"peak\":");
    Serial.print(state.peak, 1);
    Serial.print(",\"avg\":");
    Serial.print(state.average, 1);
    Serial.print(",\"alarm\":");
    Serial.print(state.alarm ? "true" : "false");
    Serial.print(",\"fault\":");
    Serial.print(state.fault ? "true" : "false");
    Serial.print(",\"windows\":");
    Serial.print(state.windows);
    Serial.print("}\r\n");
}
