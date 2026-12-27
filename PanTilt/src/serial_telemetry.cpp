#include "serial_telemetry.h"
#include "config.h"

void SerialTelemetry::begin() {
    Serial.begin(PT_SERIAL_BAUD);
    delay(100);
}

void SerialTelemetry::report(const AngleModel& model, LedState ledState) {
    uint32_t now = millis();
    if (now - lastReport_ < PT_TELEMETRY_MS) return;
    lastReport_ = now;

    const char* stateName = "idle";
    if (ledState == LedState::Moving) stateName = "moving";
    else if (ledState == LedState::AtLimit) stateName = "at_limit";

    Serial.printf(
        "{\"uptime_ms\":%lu,\"target_yaw\":%d,\"target_pitch\":%d,"
        "\"current_yaw\":%d,\"current_pitch\":%d,\"motion_complete\":%s,"
        "\"state\":\"%s\"}\n",
        (unsigned long)now,
        model.targetYaw(), model.targetPitch(),
        model.currentYaw(), model.currentPitch(),
        model.motionComplete() ? "true" : "false",
        stateName);
}
