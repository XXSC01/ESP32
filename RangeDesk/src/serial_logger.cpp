#include "serial_logger.h"
#include "config.h"

void SerialLogger::emit(const DistanceMetrics &m, uint32_t uptimeMs) {
    Serial.print('{');
    Serial.print("\"device\":\"");
    Serial.print(DEVICE_ID);
    Serial.print("\",");

    Serial.print("\"uptime_ms\":");
    Serial.print(uptimeMs);
    Serial.print(',');

    Serial.print("\"distance_cm\":");
    Serial.print(m.current, 1);
    Serial.print(',');

    Serial.print("\"ema_cm\":");
    Serial.print(m.ema, 1);
    Serial.print(',');

    Serial.print("\"min_cm\":");
    Serial.print(m.minCm, 1);
    Serial.print(',');

    Serial.print("\"max_cm\":");
    Serial.print(m.maxCm, 1);
    Serial.print(',');

    Serial.print("\"alarm\":");
    Serial.print(m.alarm ? "true" : "false");
    Serial.print(',');

    Serial.print("\"fault\":");
    Serial.print(m.fault ? "true" : "false");
    Serial.print(',');

    Serial.print("\"samples\":");
    Serial.println(m.samples);
}
