#pragma once

#include <Arduino.h>

// Single status LED: steady on when the level alarms, slow blink otherwise;
// non-blocking so it never delays the main loop.
class LedIndicator {
public:
    void begin();
    void setAlarm(bool alarm, bool fault, uint32_t nowMs);

private:
    bool _alarm;
};
