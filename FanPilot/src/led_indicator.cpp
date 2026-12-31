#include "led_indicator.h"
#include "config.h"

void LedIndicator::begin() {
    pinMode(FP_PIN_STATUS_LED, OUTPUT);
    digitalWrite(FP_PIN_STATUS_LED, LOW);
    lastToggleMs_ = millis();
}

void LedIndicator::setPattern(LedPattern pattern) {
    if (pattern == pattern_) {
        return;
    }
    pattern_ = pattern;
    lastToggleMs_ = millis();
    if (pattern == LedPattern::On) {
        lit_ = true;
        digitalWrite(FP_PIN_STATUS_LED, HIGH);
    } else if (pattern == LedPattern::Off) {
        lit_ = false;
        digitalWrite(FP_PIN_STATUS_LED, LOW);
    }
}

void LedIndicator::update() {
    const uint32_t now = millis();

    if (pattern_ == LedPattern::On || pattern_ == LedPattern::Off) {
        return;
    }

    const uint32_t halfPeriod =
        (pattern_ == LedPattern::FastBlink) ? FP_LED_FAST_MS : FP_LED_SLOW_MS;

    if (now - lastToggleMs_ >= halfPeriod) {
        lastToggleMs_ = now;
        lit_ = !lit_;
        digitalWrite(FP_PIN_STATUS_LED, lit_ ? HIGH : LOW);
    }
}
