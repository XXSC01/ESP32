#include "led_indicator.h"
#include "config.h"

LedIndicator::LedIndicator(int pin)
    : _pin(pin), _alarm(false), _fault(false),
      _lastToggle(0), _ledOn(false) {}

void LedIndicator::begin() {
    pinMode(_pin, OUTPUT);
    digitalWrite(_pin, LOW);
}

void LedIndicator::setAlarm(bool active) {
    _alarm = active;
}

void LedIndicator::setFault(bool active) {
    _fault = active;
}

void LedIndicator::update() {
    uint32_t now = millis();
    uint32_t halfPeriod;
    bool blink;

    if (_fault) {
        blink = true;
        halfPeriod = 500UL / LED_FAULT_HZ;  // 低频慢闪
    } else if (_alarm) {
        blink = true;
        halfPeriod = 500UL / LED_ALARM_HZ;  // 高频快闪
    } else {
        blink = false;
    }

    if (!blink) {
        _ledOn = false;
        digitalWrite(_pin, LOW);
        return;
    }

    if (now - _lastToggle >= halfPeriod) {
        _lastToggle = now;
        _ledOn = !_ledOn;
        digitalWrite(_pin, _ledOn ? HIGH : LOW);
    }
}
