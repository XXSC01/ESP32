#pragma once

#include <Arduino.h>
#include "mic_sensor.h"

// Smoothed level, held peak and alarm state derived from raw RMS windows.
struct LevelState {
    float level;        // 0..100 current level
    float peak;         // held peak level (0..100) with timed decay
    float average;      // EMA average level (0..100)
    bool alarm;         // level above ALARM_LEVEL_THRESHOLD
    bool fault;         // mirrored ADC fault flag
    uint32_t windows;  // number of windows processed since boot
};

// Converts RMS counts onto a 0..100 scale, keeps a decaying peak marker and an
// EMA average, and flags the alarm threshold.
class LevelMeter {
public:
    LevelMeter();
    void update(const MicWindow &window, uint32_t nowMs);
    void resetPeak();
    const LevelState &state() const;

private:
    LevelState _state;
    uint32_t _peakHoldUntil;
    float rmsToLevel(float rms) const;
};
