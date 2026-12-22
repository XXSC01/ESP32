#include "led_indicator.h"
#include "config.h"

void LedIndicator::begin() {
    pinMode(VB_PIN_LED, OUTPUT);
    digitalWrite(VB_PIN_LED, HIGH);
    alarm_ = false;
    state_ = true;
}

void LedIndicator::setAlarm(bool alarm) {
    alarm_ = alarm;
    if (!alarm_) {
        digitalWrite(VB_PIN_LED, HIGH);
        state_ = true;
    }
}

void LedIndicator::loop() {
    if (!alarm_) {
        return;  // solid on, handled in setAlarm
    }
    uint32_t now = millis();
    if (now - lastToggleMs_ >= 250) {
        lastToggleMs_ = now;
        state_ = !state_;
        digitalWrite(VB_PIN_LED, state_ ? HIGH : LOW);
    }
}
