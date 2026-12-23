#pragma once
#include <Arduino.h>

// Minimal SSD1306 128x64 I2C panel driver. Framebuffer painting plus a small
// built-in 5x7 font; no external graphics library is used.
class OledDisplay {
public:
    bool     begin();
    void     clear();
    void     fillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool on);
    void     drawText(uint8_t x, uint8_t y, const String& text);
    void     drawText(uint8_t x, uint8_t y, const char* text);
    void     show();

private:
    uint8_t  buffer_[128 * 64 / 8];
    bool     ready_ = false;

    void     command(uint8_t c);
    void     setPixel(uint8_t x, uint8_t y, bool on);
    static const uint8_t* glyph(char c);
};
