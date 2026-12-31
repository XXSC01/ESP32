#pragma once

#include <Arduino.h>

enum class LedPattern {
    Off,
    On,
    SlowBlink,
    FastBlink
};

// Non-blocking status LED driven by millis() timing.
class LedIndicator {
public:
    void begin();
    void setPattern(LedPattern pattern);
    void update();

private:
    LedPattern pattern_ = LedPattern::Off;
    bool lit_ = false;
    uint32_t lastToggleMs_ = 0;
};
