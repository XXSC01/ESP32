#include "rgb_indicator.h"
#include "config.h"

void RgbIndicator::begin() {
    if (CB_PIN_LED_R >= 0) pinMode(CB_PIN_LED_R, OUTPUT);
    if (CB_PIN_LED_G >= 0) pinMode(CB_PIN_LED_G, OUTPUT);
    if (CB_PIN_LED_B >= 0) pinMode(CB_PIN_LED_B, OUTPUT);
    writeColor(0, 0, 0);
    setState(RgbState::Idle);
}

void RgbIndicator::writeColor(uint8_t r, uint8_t g, uint8_t b) {
    if (CB_PIN_LED_R >= 0) digitalWrite(CB_PIN_LED_R, r > 0 ? HIGH : LOW);
    if (CB_PIN_LED_G >= 0) digitalWrite(CB_PIN_LED_G, g > 0 ? HIGH : LOW);
    if (CB_PIN_LED_B >= 0) digitalWrite(CB_PIN_LED_B, b > 0 ? HIGH : LOW);
}

void RgbIndicator::setState(RgbState state) {
    if (state_ == state) return;
    state_ = state;
    flashOn_ = false;
    lastToggleMs_ = millis();
    if (state_ == RgbState::Idle)       writeColor(0, 255, 0);
    else if (state_ == RgbState::Answered) writeColor(0, 0, 255);
}

void RgbIndicator::loop() {
    if (state_ != RgbState::Pending) return;
    uint32_t now = millis();
    if (now - lastToggleMs_ < 350) return;
    lastToggleMs_ = now;
    flashOn_ = !flashOn_;
    writeColor(flashOn_ ? 255 : 0, 0, 0);
}
