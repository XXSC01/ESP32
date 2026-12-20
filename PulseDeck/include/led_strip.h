#ifndef LED_STRIP_H
#define LED_STRIP_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

class LedStrip {
public:
    void begin();
    void setPixel(uint8_t index, uint8_t r, uint8_t g, uint8_t b);
    void setPixelHSV(uint8_t index, uint16_t hue, uint8_t sat, uint8_t val);
    void clear();
    void show();
    uint8_t count() const { return LED_COUNT; }
    // Brightness level 0..2, mapped to a capped duty range.
    void setBrightnessLevel(uint8_t level);
    uint8_t brightnessLevel() const { return brightnessLevel_; }

private:
    Adafruit_NeoPixel pixels_;
    uint8_t brightnessLevel_ = 1;
    uint8_t currentBrightness() const;
};

#endif // LED_STRIP_H
