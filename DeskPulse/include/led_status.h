#ifndef LED_STATUS_H
#define LED_STATUS_H

#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#include "config.h"

enum class StatusLevel : uint8_t {
    Comfort = 0,      // green
    MinorOff = 1,     // yellow: one metric outside range
    MajorOff = 2,     // red: two or more outside, or hard temp limit
    FocusMode = 3     // blue: manual focus mode
};

class LedStatus {
public:
    void begin();
    void setStatus(StatusLevel level, bool breathe = false);
    void update();

private:
    Adafruit_NeoPixel pixels_{NEOPIXEL_COUNT, PIN_NEOPIXEL, NEOPIXEL_TYPE};
    StatusLevel current_ = StatusLevel::Comfort;
    unsigned long lastUpdate_ = 0;
    bool breathe_ = false;

    uint32_t colorFor(StatusLevel level) const;
    void render(uint32_t color);
};

#endif // LED_STATUS_H
