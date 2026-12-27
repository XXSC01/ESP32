#include "status_led.h"
#include "config.h"

void StatusLed::begin() {
    if (PT_PIN_STATUS_LED >= 0) {
        pinMode(PT_PIN_STATUS_LED, OUTPUT);
        digitalWrite(PT_PIN_STATUS_LED, LOW);
    }
}

void StatusLed::setState(LedState state) {
    state_ = state;
}

void StatusLed::loop() {
    if (PT_PIN_STATUS_LED < 0) return;

    uint32_t now = millis();
    if (state_ == LedState::Moving) {
        if (now - lastToggle_ >= 180) {
            lastToggle_ = now;
            ledOn_ = !ledOn_;
            digitalWrite(PT_PIN_STATUS_LED, ledOn_ ? HIGH : LOW);
        }
    } else if (state_ == LedState::AtLimit) {
        digitalWrite(PT_PIN_STATUS_LED, HIGH);
        ledOn_ = true;
    } else {
        digitalWrite(PT_PIN_STATUS_LED, LOW);
        ledOn_ = false;
    }
}
