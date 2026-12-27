#pragma once
#include <Arduino.h>
#include "angle_model.h"
#include "status_led.h"

// Periodic JSON telemetry on the USB serial port. The Python monitor parses
// one JSON object per line; no network service is started.
class SerialTelemetry {
public:
    void begin();
    void report(const AngleModel& model, LedState ledState);

private:
    uint32_t lastReport_ = 0;
};
