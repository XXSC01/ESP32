#include "telemetry.h"
#include "config.h"

void Telemetry::begin() {
    Serial.begin(DC_SERIAL_BAUD);
    lastMs_ = millis();
    Serial.println("uptime_ms,event,grip_state,grip_angle,wrist_angle,moving");
}

void Telemetry::emit(const GripperModel& model, const char* event) {
    Serial.print(millis());
    Serial.print(',');
    Serial.print(event);
    Serial.print(',');
    Serial.print(model.gripState() == GripState::Open ? "OPEN" : "SHUT");
    Serial.print(',');
    Serial.print(model.gripAngle());
    Serial.print(',');
    Serial.print(model.wristAngle());
    Serial.print(',');
    Serial.print(model.moving() ? 1 : 0);
    Serial.println();
}

void Telemetry::periodic(const GripperModel& model) {
    const uint32_t now = millis();
    if (now - lastMs_ >= DC_TELEMETRY_MS) {
        lastMs_ = now;
        emit(model, "tick");
    }
}
