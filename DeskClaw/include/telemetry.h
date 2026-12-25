#pragma once

#include <Arduino.h>
#include "gripper_model.h"

// Telemetry emits CSV rows over the hardware serial port. The header row is
// printed once at boot; event rows follow immediately on user actions, and
// periodic "tick" rows keep the stream flowing at a fixed interval.
class Telemetry {
public:
    void begin();
    void emit(const GripperModel& model, const char* event);
    void periodic(const GripperModel& model);

private:
    uint32_t lastMs_ = 0;
};
