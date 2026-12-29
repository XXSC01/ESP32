#include "button_input.h"
#include "config.h"

ButtonInput::ButtonInput(int pin)
    : _pin(pin), _stableState(HIGH), _lastRaw(HIGH),
      _debounceStart(0), _pressStart(0), _longFired(false),
      _shortEvent(false), _longEvent(false) {}

void ButtonInput::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _stableState = digitalRead(_pin);
    _lastRaw = _stableState;
}

void ButtonInput::update() {
    bool raw = digitalRead(_pin);
    uint32_t now = millis();

    if (raw != _lastRaw) {
        _debounceStart = now;
        _lastRaw = raw;
    }

    // 电平稳定超过去抖时间后确认状态
    if (now - _debounceStart >= DEBOUNCE_MS && raw != _stableState) {
        _stableState = raw;
        if (_stableState == LOW) {
            // 按下
            _pressStart = now;
            _longFired = false;
        }
    }

    if (_stableState == LOW) {
        // 按住期间检测长按
        if (!_longFired && now - _pressStart >= LONG_PRESS_MS) {
            _longFired = true;
            _longEvent = true;
        }
    } else {
        // 松手：未触发长按则记为短按
        if (!_longFired && now - _pressStart > DEBOUNCE_MS && _pressStart != 0) {
            _shortEvent = true;
        }
        _pressStart = 0;
    }
}

void ButtonInput::clearEvents() {
    _shortEvent = false;
    _longEvent = false;
}
