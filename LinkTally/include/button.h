#pragma once
#include <Arduino.h>

// Debounced push button with short-press and long-press edge events.
// The button is wired to GND; the internal pull-up keeps the idle level HIGH.
class TallyButton {
public:
    void begin(int8_t pin);
    void update();                  // call every loop iteration
    bool takeShortPress();          // true once after a released short press
    bool takeLongPress();            // true once when a long hold fires

private:
    int8_t pin_ = -1;
    int stableLevel_ = HIGH;
    int rawLevel_ = HIGH;
    uint32_t lastChangeMs_ = 0;
    bool longPressFired_ = false;
    bool shortEvent_ = false;
    bool longEvent_ = false;
};
