#include "led_indicator.h"
#include "config.h"

void LedIndicator::begin() {
    pinMode(SS_PIN_STATUS_LED, OUTPUT);
    digitalWrite(SS_PIN_STATUS_LED, LOW);
    _on = false;
    _lastToggleMs = 0;
}

void LedIndicator::setState(LedState state) {
    _state = state;
}

void LedIndicator::loop() {
    unsigned long now = millis();
    bool steady = true;
    uint16_t periodMs = 0;

    switch (_state) {
        case LedState::Moving:
            steady = false;
            periodMs = 400;
            break;
        case LedState::Fault:
            steady = false;
            periodMs = 120;
            break;
        case LedState::AtLimit:
            _on = true;
            break;
        case LedState::Idle:
        default:
            _on = false;
            break;
    }

    if (!steady) {
        if (now - _lastToggleMs >= periodMs) {
            _lastToggleMs = now;
            _on = !_on;
        }
    }

    digitalWrite(SS_PIN_STATUS_LED, _on ? HIGH : LOW);
}
