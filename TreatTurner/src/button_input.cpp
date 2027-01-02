#include "button_input.h"

ButtonInput::ButtonInput(int pin, unsigned long debounceMs)
    : _pin(pin),
      _debounceMs(debounceMs),
      _stableLevel(HIGH),
      _lastRaw(HIGH),
      _lastChangeMs(0),
      _pressStartMs(0),
      _shortEvent(false) {}

void ButtonInput::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _stableLevel = digitalRead(_pin);
    _lastRaw = _stableLevel;
    _lastChangeMs = millis();
}

void ButtonInput::update() {
    const bool raw = digitalRead(_pin);
    const unsigned long now = millis();

    if (raw != _lastRaw) {
        _lastRaw = raw;
        _lastChangeMs = now;
    }

    if (now - _lastChangeMs < _debounceMs || raw == _stableLevel) {
        return;
    }

    const bool previous = _stableLevel;
    _stableLevel = raw;

    if (previous == HIGH && _stableLevel == LOW) {
        _pressStartMs = now;
    } else if (previous == LOW && _stableLevel == HIGH) {
        if (now - _pressStartMs < 1000) {
            _shortEvent = true;
        }
    }
}

bool ButtonInput::consumeShortPress() {
    const bool event = _shortEvent;
    _shortEvent = false;
    return event;
}
