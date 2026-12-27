#pragma once

#include <Arduino.h>

// Active-low push button with debounce, short-press and long-press detection.
// Events are latched and consumed through the take*() accessors so the main
// loop can read them once per iteration.
class GateButton {
public:
    void begin(uint8_t pin);
    void update();

    bool takeShortPress();
    bool takeLongPress();

private:
    uint8_t pin_ = 0;
    bool lastState_ = HIGH;
    bool pressed_ = false;
    bool longFired_ = false;
    bool shortPressed_ = false;
    bool longPressed_ = false;
    uint32_t pressStartMs_ = 0;
};
