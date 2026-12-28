#pragma once

#include <Arduino.h>

// Debounced push button with distinct short-press and long-press events.
enum ButtonEvent : uint8_t {
    BTN_NONE = 0,
    BTN_SHORT_PRESS,
    BTN_LONG_PRESS
};

class ButtonInput {
public:
    void begin();
    ButtonEvent update(uint32_t nowMs);

private:
    bool _lastStable;
    bool _lastRaw;
    uint32_t _changeAt;
    uint32_t _pressStartedAt;
    bool _longFired;
};
