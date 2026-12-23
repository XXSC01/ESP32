#pragma once
#include <Arduino.h>

// Debounced push button with short-press and long-press edge events.
// The button pin is wired to GND and uses the internal pull-up.
class ButtonInput {
public:
    void     begin(int pin);
    void     loop();
    bool     shortPress();   // consume one queued short-press event
    bool     longPress();    // consume one queued long-press event

private:
    int      pin_ = -1;
    bool     lastLevel_ = HIGH;
    bool     pressed_ = false;
    bool     longFired_ = false;
    uint32_t pressStartMs_ = 0;
    uint32_t lastChangeMs_ = 0;
    bool     shortPending_ = false;
    bool     longPending_ = false;
};
