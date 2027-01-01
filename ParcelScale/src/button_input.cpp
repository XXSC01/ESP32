#include "button_input.h"

ButtonInput::ButtonInput(int pin, unsigned long debounceMs,
                         unsigned long longPressMs)
    : _pin(pin),
      _debounceMs(debounceMs),
      _longPressMs(longPressMs),
      _stableLevel(HIGH),
      _lastRaw(HIGH),
      _lastChangeMs(0),
      _pressStartMs(0),
      _longFired(false),
      _shortEvent(false),
      _longEvent(false) {}

void ButtonInput::begin() {
    pinMode(_pin, INPUT_PULLUP);
    _stableLevel = digitalRead(_pin);
    _lastRaw = _stableLevel;
}

void ButtonInput::update() {
    bool raw = digitalRead(_pin);
    unsigned long now = millis();

    if (raw != _lastRaw) {
        _lastRaw = raw;
        _lastChangeMs = now;
    }

    // 电平稳定超过消抖时间才采纳。
    if ((now - _lastChangeMs) >= _debounceMs && raw != _stableLevel) {
        bool previous = _stableLevel;
        _stableLevel = raw;

        if (previous == HIGH && _stableLevel == LOW) {
            // 按下沿：开始计时。
            _pressStartMs = now;
            _longFired = false;
        } else if (previous == LOW && _stableLevel == HIGH) {
            // 松开沿：若未触发长按且按压时长不足，记为短按。
            if (!_longFired && (now - _pressStartMs) < _longPressMs) {
                _shortEvent = true;
            }
            _longFired = false;
        }
    }

    // 按住达到长按阈值，立即产生长按事件。
    if (_stableLevel == LOW && !_longFired &&
        (now - _pressStartMs) >= _longPressMs) {
        _longFired = true;
        _longEvent = true;
    }
}

bool ButtonInput::consumeShortPress() {
    bool e = _shortEvent;
    _shortEvent = false;
    return e;
}

bool ButtonInput::consumeLongPress() {
    bool e = _longEvent;
    _longEvent = false;
    return e;
}
