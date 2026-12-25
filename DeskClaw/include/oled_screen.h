#pragma once

#include <Arduino.h>
#include "gripper_model.h"

// OledScreen drives a 128x64 SSD1306 display directly over Wire (I2C) with a
// compact built-in 5x7 font. It renders the grip state, wrist angle and
// motion status from the GripperModel; no external graphics library is used.
class OledScreen {
public:
    bool begin();
    void render(const GripperModel& model);

private:
    bool ready_ = false;
    uint8_t buffer_[DC_OLED_WIDTH * (DC_OLED_HEIGHT / 8)];

    void command(uint8_t c);
    void setPixel(uint8_t x, uint8_t y, bool on);
    void clear();
    void refresh();
    void drawText(uint8_t x, uint8_t y, const char* text);
    static const uint8_t* glyph(char c);
};
