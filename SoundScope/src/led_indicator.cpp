#include "led_indicator.h"
#include "config.h"

void LedIndicator::begin() {
    pinMode(STATUS_LED_PIN, OUTPUT);
    digitalWrite(STATUS_LED_PIN, LOW);
    _alarm = false;
}

void LedIndicator::setAlarm(bool alarm, bool fault, uint32_t nowMs) {
    _alarm = alarm;

    if (fault) {
        // Fault: slow 1 Hz blink to flag a disconnected microphone front end.
        const bool on = (nowMs / 500) % 2 == 0;
        digitalWrite(STATUS_LED_PIN, on ? HIGH : LOW);
        return;
    }

    if (alarm) {
        // Alarm: fast 4 Hz blink above the threshold.
        const bool on = (nowMs / 125) % 2 == 0;
        digitalWrite(STATUS_LED_PIN, on ? HIGH : LOW);
    } else {
        digitalWrite(STATUS_LED_PIN, LOW);
    }
}
