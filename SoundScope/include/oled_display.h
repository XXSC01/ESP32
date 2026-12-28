#pragma once

#include <Arduino.h>
#include <Wire.h>

// Minimal self-drawn SSD1306 128x64 panel driver. No external graphics
// library: a small built-in 5x7 glyph set plus a framebuffer buffer.
class OledDisplay {
public:
    static constexpr uint8_t WIDTH  = 128;
    static constexpr uint8_t HEIGHT = 64;

    void begin(TwoWire &wire);
    void clear();
    void flush();

    // Draw a horizontal level bar (level/peak in 0..1) inside the given rect.
    void drawBar(uint8_t x, uint8_t y, uint8_t w, uint8_t h,
                 float level, float peak);
    // Draw text at top-left pixel position; unsupported glyphs render blank.
    void drawText(uint8_t x, uint8_t y, const char *text);
    uint8_t textWidth(const char *text) const;

private:
    TwoWire *_wire;
    uint8_t _buffer[WIDTH * HEIGHT / 8];

    void command(uint8_t cmd);
    void setPixel(uint8_t x, uint8_t y, bool on);
    static const uint8_t *glyphFor(char c);
};
