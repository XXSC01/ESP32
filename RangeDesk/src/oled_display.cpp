#include "oled_display.h"
#include "config.h"
#include <Wire.h>
#include <stdio.h>
#include <math.h>

// 精简 5x7 点阵：每列一个字节，bit0 为最上行。顺序：
// 空格, 0-9, A-Z, '-', '.', ':'
static const uint8_t FONT[40][5] = {
    {0x00, 0x00, 0x00, 0x00, 0x00}, // space
    {0x3E, 0x51, 0x49, 0x45, 0x3E}, // 0
    {0x00, 0x42, 0x7F, 0x40, 0x00}, // 1
    {0x42, 0x61, 0x51, 0x49, 0x46}, // 2
    {0x21, 0x41, 0x45, 0x4B, 0x31}, // 3
    {0x18, 0x14, 0x12, 0x7F, 0x10}, // 4
    {0x27, 0x45, 0x45, 0x45, 0x39}, // 5
    {0x3C, 0x4A, 0x49, 0x49, 0x30}, // 6
    {0x01, 0x71, 0x09, 0x05, 0x03}, // 7
    {0x36, 0x49, 0x49, 0x49, 0x36}, // 8
    {0x06, 0x49, 0x49, 0x29, 0x1E}, // 9
    {0x7E, 0x11, 0x11, 0x11, 0x7E}, // A
    {0x7F, 0x49, 0x49, 0x49, 0x36}, // B
    {0x3E, 0x41, 0x41, 0x41, 0x22}, // C
    {0x7F, 0x41, 0x41, 0x22, 0x1C}, // D
    {0x7F, 0x49, 0x49, 0x49, 0x41}, // E
    {0x7F, 0x09, 0x09, 0x09, 0x01}, // F
    {0x3E, 0x41, 0x49, 0x49, 0x2E}, // G
    {0x7F, 0x08, 0x08, 0x08, 0x7F}, // H
    {0x00, 0x41, 0x7F, 0x41, 0x00}, // I
    {0x20, 0x40, 0x41, 0x3F, 0x01}, // J
    {0x7F, 0x08, 0x14, 0x22, 0x41}, // K
    {0x7F, 0x40, 0x40, 0x40, 0x40}, // L
    {0x7F, 0x02, 0x0C, 0x02, 0x7F}, // M
    {0x7F, 0x04, 0x08, 0x10, 0x7F}, // N
    {0x3E, 0x41, 0x41, 0x41, 0x3E}, // O
    {0x7F, 0x09, 0x09, 0x09, 0x06}, // P
    {0x3E, 0x41, 0x51, 0x21, 0x5E}, // Q
    {0x7F, 0x09, 0x19, 0x29, 0x46}, // R
    {0x46, 0x49, 0x49, 0x49, 0x31}, // S
    {0x01, 0x01, 0x7F, 0x01, 0x01}, // T
    {0x3F, 0x40, 0x40, 0x40, 0x3F}, // U
    {0x1F, 0x20, 0x40, 0x20, 0x1F}, // V
    {0x3F, 0x40, 0x38, 0x40, 0x3F}, // W
    {0x63, 0x14, 0x08, 0x14, 0x63}, // X
    {0x07, 0x08, 0x70, 0x08, 0x07}, // Y
    {0x61, 0x51, 0x49, 0x45, 0x43}, // Z
    {0x00, 0x00, 0x7F, 0x00, 0x00}, // -
    {0x00, 0x00, 0x00, 0x00, 0x40}, // .
    {0x00, 0x36, 0x36, 0x00, 0x00}  // :
};

static uint8_t glyphIndex(char c) {
    if (c >= '0' && c <= '9') return static_cast<uint8_t>(1 + (c - '0'));
    if (c >= 'A' && c <= 'Z') return static_cast<uint8_t>(11 + (c - 'A'));
    if (c == '-') return 37;
    if (c == '.') return 38;
    if (c == ':') return 39;
    return 0;
}

void OledDisplay::command(uint8_t c) {
    Wire.beginTransmission(OLED_ADDR);
    Wire.write(0x00);
    Wire.write(c);
    Wire.endTransmission();
}

void OledDisplay::begin() {
    Wire.begin(PIN_SDA, PIN_SCL);
    static const uint8_t initSeq[] = {
        0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40,
        0x8D, 0x14, 0x20, 0x00, 0xA1, 0xC8, 0xDA, 0x12,
        0x81, 0xCF, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6, 0xAF
    };
    for (uint8_t c : initSeq) {
        command(c);
    }
    clear();
    writeBuffer();
}

void OledDisplay::clear() {
    for (uint16_t i = 0; i < sizeof(_fb); ++i) {
        _fb[i] = 0x00;
    }
}

void OledDisplay::setPixel(uint8_t col, uint8_t row, bool on) {
    if (col >= 128 || row >= 64) return;
    uint8_t page = row >> 3;
    uint8_t bit = row & 0x07;
    uint16_t idx = static_cast<uint16_t>(page) * 128 + col;
    if (on) {
        _fb[idx] |= static_cast<uint8_t>(1 << bit);
    } else {
        _fb[idx] &= static_cast<uint8_t>(~(1 << bit));
    }
}

void OledDisplay::drawChar(uint8_t x, uint8_t page, char c) {
    const uint8_t *g = FONT[glyphIndex(c)];
    for (uint8_t cx = 0; cx < 5; ++cx) {
        uint8_t bits = g[cx];
        for (uint8_t ry = 0; ry < 7; ++ry) {
            setPixel(static_cast<uint8_t>(x + cx),
                     static_cast<uint8_t>(page * 8 + ry),
                     (bits >> ry) & 0x01);
        }
    }
}

void OledDisplay::drawString(uint8_t x, uint8_t page, const char *str) {
    uint8_t col = x;
    for (const char *p = str; *p != '\0'; ++p) {
        drawChar(col, page, *p);
        col = static_cast<uint8_t>(col + 6);
    }
}

void OledDisplay::drawBar(uint8_t x, uint8_t page, uint8_t width,
                          uint8_t height, uint8_t ratio) {
    if (ratio > 100) ratio = 100;
    uint16_t filled = static_cast<uint16_t>(width) * ratio / 100;
    for (uint8_t cx = 0; cx < width; ++cx) {
        bool on = cx < filled;
        for (uint8_t ry = 0; ry < height; ++ry) {
            setPixel(static_cast<uint8_t>(x + cx),
                     static_cast<uint8_t>(page * 8 + ry), on);
        }
    }
}

void OledDisplay::writeBuffer() {
    for (uint8_t page = 0; page < 8; ++page) {
        command(0x21);
        command(0x00);
        command(0x7F);
        command(0x22);
        command(page);
        command(page);
        Wire.beginTransmission(OLED_ADDR);
        Wire.write(0x40);
        for (uint8_t col = 0; col < 128; ++col) {
            Wire.write(_fb[static_cast<uint16_t>(page) * 128 + col]);
        }
        Wire.endTransmission();
    }
}

static const char *statusText(const DistanceMetrics &m) {
    if (m.fault) return "FAULT";
    if (m.alarm) return "ALARM";
    return "READY";
}

void OledDisplay::renderPage1(const DistanceMetrics &m) {
    clear();
    drawString(0, 0, "RANGE DESK");

    char value[16];
    if (m.fault) {
        snprintf(value, sizeof(value), " --.-");
    } else {
        snprintf(value, sizeof(value), "%5.1f", m.current);
    }
    drawString(0, 2, value);
    drawString(96, 3, "CM");

    // 接近度条形图：越近填充越多
    uint8_t ratio = 0;
    if (!m.fault) {
        float frac = m.current / MAX_VALID_CM;
        if (frac < 0.0f) frac = 0.0f;
        if (frac > 1.0f) frac = 1.0f;
        ratio = static_cast<uint8_t>((1.0f - frac) * 100.0f + 0.5f);
    }
    drawBar(4, 5, 120, 7, ratio);

    drawString(0, 7, statusText(m));
    writeBuffer();
}

void OledDisplay::renderPage2(const DistanceMetrics &m) {
    clear();
    drawString(0, 0, "STATISTICS");

    char line[24];
    snprintf(line, sizeof(line), "MIN %5.1f", m.fault ? 0.0f : m.minCm);
    drawString(0, 2, line);
    snprintf(line, sizeof(line), "MAX %5.1f", m.fault ? 0.0f : m.maxCm);
    drawString(0, 3, line);

    snprintf(line, sizeof(line), "N %lu", (unsigned long)m.samples);
    drawString(0, 5, line);

    drawString(0, 7, statusText(m));
    writeBuffer();
}
