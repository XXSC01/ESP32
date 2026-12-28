#include "button_input.h"
#include "config.h"

void ButtonInput::begin() {
    pinMode(BUTTON_PIN, INPUT_PULLUP);
    _lastStable = digitalRead(BUTTON_PIN);
    _lastRaw = _lastStable;
    _changeAt = 0;
    _pressStartedAt = 0;
    _longFired = false;
}

ButtonEvent ButtonInput::update(uint32_t nowMs) {
    const bool raw = digitalRead(BUTTON_PIN);

    if (raw != _lastRaw) {
        _lastRaw = raw;
        _changeAt = nowMs;
    }

    // Debounce: stable level must hold for BUTTON_DEBOUNCE_MS.
    if (raw == _lastStable || (nowMs - _changeAt) < BUTTON_DEBOUNCE_MS) {
        return BTN_NONE;
    }

    _lastStable = raw;

    // Button wired to GND with pull-up: pressed = LOW.
    if (raw == LOW) {
        _pressStartedAt = nowMs;
        _longFired = false;
        return BTN_NONE;
    }

    // Released edge.
    if (_longFired) {
        return BTN_NONE;
    }
    if ((nowMs - _pressStartedAt) >= BUTTON_LONG_PRESS_MS) {
        _longFired = true;
        return BTN_LONG_PRESS;
    }
    return BTN_SHORT_PRESS;
}
