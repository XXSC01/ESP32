#include "serial_logger.h"
#include "config.h"

void SerialLogger::begin() {
    Serial.begin(SS_SERIAL_BAUD);
    _lastReportMs = 0;
}

void SerialLogger::report(const StageController& stage, LedState led) {
    unsigned long now = millis();
    if (now - _lastReportMs < SS_TELEMETRY_MS) return;
    _lastReportMs = now;

    const char* dir = stage.direction() == StageDirection::Forward
                          ? "forward"
                          : (stage.direction() == StageDirection::Backward ? "backward" : "stopped");
    const char* ledName = led == LedState::Moving
                              ? "moving"
                              : (led == LedState::AtLimit ? "at_limit"
                                                          : (led == LedState::Fault ? "fault" : "idle"));

    Serial.print("{\"device\":\"stepstage-01\",\"uptime_ms\":");
    Serial.print(now);
    Serial.print(",\"position\":");
    Serial.print(stage.position());
    Serial.print(",\"target\":");
    Serial.print(stage.target());
    Serial.print(",\"moving\":");
    Serial.print(stage.moving() ? "true" : "false");
    Serial.print(",\"direction\":\"");
    Serial.print(dir);
    Serial.print('"');
    Serial.print(",\"home_hit\":");
    Serial.print(stage.homeHit() ? "true" : "false");
    Serial.print(",\"far_hit\":");
    Serial.print(stage.farHit() ? "true" : "false");
    Serial.print(",\"fault\":");
    Serial.print(stage.fault() ? "true" : "false");
    Serial.print(",\"homing\":");
    Serial.print(stage.homing() ? "true" : "false");
    Serial.print(",\"steps_moved\":");
    Serial.print(stage.stepsMoved());
    Serial.print(",\"led\":\"");
    Serial.print(ledName);
    Serial.print("\"}\n");
}
