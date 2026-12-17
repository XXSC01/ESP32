#include "led_status.h"
#include "config.h"

void LedStatus::begin() {
    pixels_.begin(NEOPIXEL_COUNT, PIN_NEOPIXEL, NEOPIXEL_TYPE);
    pixels_.clear();
    pixels_.show();
}

uint32_t LedStatus::colorFor(StatusLevel level) const {
    switch (level) {
        case StatusLevel::Comfort:    return pixels_.Color(0, 255, 0);    // green
        case StatusLevel::MinorOff:   return pixels_.Color(255, 200, 0);  // yellow
        case StatusLevel::MajorOff:    return pixels_.Color(255, 0, 0);   // red
        case StatusLevel::FocusMode:  return pixels_.Color(0, 120, 255); // blue
    }
    return pixels_.Color(0, 0, 0);
}

void LedStatus::render(uint32_t color) {
    for (uint16_t i = 0; i < pixels_.numPixels(); i++) {
        pixels_.setPixelColor(i, color);
    }
    pixels_.show();
}

void LedStatus::setStatus(StatusLevel level, bool breathe) {
    current_ = level;
    breathe_ = breathe;
    lastUpdate_ = 0; // force immediate render
}

void LedStatus::update() {
    unsigned long now = millis();
    if (now - lastUpdate_ < LED_UPDATE_MS) return;
    lastUpdate_ = now;

    uint32_t base = colorFor(current_);
    if (!breathe_) {
        render(base);
        return;
    }

    // Simple sine-breathing on brightness.
    float phase = (now % 2000UL) / 2000.0f * 2.0f * PI;
    float factor = 0.35f + 0.65f * (0.5f + 0.5f * sin(phase));
    uint8_t r = (uint8_t)((pixels_.Color(base >> 16, 0, 0) >> 16) * factor);
    uint8_t g = (uint8_t)(((base >> 8) & 0xFF) * factor);
    uint8_t b = (uint8_t)((base & 0xFF) * factor);
    render(pixels_.Color(r, g, b));
}
