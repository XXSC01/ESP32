#pragma once

#include <Arduino.h>

// Counts rising edges on the fan tachometer open-drain output and computes
// revolutions per minute over a fixed sliding window. The ISR only increments
// a volatile counter; all arithmetic happens in update() on the main loop.
class Tachometer {
public:
    void begin();

    // Call every loop iteration; recomputes RPM once per window.
    void update();

    uint32_t rpm() const { return rpm_; }
    uint32_t pulseCount() const { return pulses_; }

private:
    static void IRAM_ATTR isrTrampoline(void* arg);
    void IRAM_ATTR onEdge();

    volatile uint32_t pulses_ = 0;
    uint32_t lastWindowMs_ = 0;
    uint32_t lastWindowPulses_ = 0;
    uint32_t rpm_ = 0;
};
