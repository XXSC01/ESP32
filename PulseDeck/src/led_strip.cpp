#include "led_strip.h"
#include "config.h"

void LedStrip::begin() {
    pixels_ = Adafruit_NeoPixel(LED_COUNT, LED_DATA_PIN, NEO_GRB + NEO_KHZ800);
    pixels_.begin();
    pixels_.clear();
    pixels_.setBrightness(LED_MIN_BRIGHTNESS);
    pixels_.show();
    brightnessLevel_ = 1;
}

uint8_t LedStrip::currentBrightness() const {
    switch (brightnessLevel_) {
        case 0: return LED_MIN_BRIGHTNESS;
        case 2: return LED_MAX_BRIGHTNESS;
        default: return (LED_MIN_BRIGHTNESS + LED_MAX_BRIGHTNESS) / 2;
    }
}

void LedStrip::setBrightnessLevel(uint8_t level) {
    brightnessLevel_ = level > 2 ? 2 : level;
    pixels_.setBrightness(currentBrightness());
}

void LedStrip::setPixel(uint8_t index, uint8_t r, uint8_t g, uint8_t b) {
    if (index >= LED_COUNT) return;
    pixels_.setPixelColor(index, pixels_.Color(r, g, b));
}

void LedStrip::setPixelHSV(uint8_t index, uint16_t hue, uint8_t sat, uint8_t val) {
    if (index >= LED_COUNT) return;
    pixels_.setPixelColor(index, pixels_.ColorHSV(hue, sat, val));
}

void LedStrip::clear() {
    pixels_.clear();
}

void LedStrip::show() {
    pixels_.show();
}
