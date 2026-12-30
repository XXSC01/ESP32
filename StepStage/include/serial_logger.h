#pragma once

#include <Arduino.h>
#include "stage_controller.h"
#include "led_indicator.h"

// ---------------------------------------------------------------------------
// SerialLogger: periodic JSON telemetry on the USB serial port. One compact
// JSON object per line, parsed by tools/stepstage_monitor.py.
// ---------------------------------------------------------------------------

class SerialLogger {
public:
    void begin();
    void report(const StageController& stage, LedState led);

private:
    unsigned long _lastReportMs = 0;
};
