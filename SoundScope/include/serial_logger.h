#pragma once

#include <Arduino.h>
#include "level_meter.h"

// Serial telemetry: emits one compact JSON line per telemetry interval.
class SerialLogger {
public:
    void begin();
    void emit(const LevelState &state, uint32_t nowMs);
};
