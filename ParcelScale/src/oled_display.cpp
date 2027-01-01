#include "oled_display.h"
#include <Wire.h>

namespace {

// 5x7 列行点阵：每字节为一列，bit0 为最上行。仅收录界面用到的字符。
struct Glyph {
    char ch;
    uint8_t col[5];
};

const Glyph kFont[] = {
    {' ', {0x00, 0x00, 0x00, 0x00, 0x00}},
    {'.', {0x00, 0x60, 0x60, 0x00, 0x00}},
    {'-', {0x08, 0x08, 0x08, 0x08, 0x08}},
    {'+', {0x08, 0x08, 0x3E, 0x08, 0x08}},
    {':', {0x00, 0x36, 0x36, 0x00, 0x00}},
    {'/', {0x20, 0x10, 0x08, 0x04, 0x02}},
    {'0', {0x3E, 0x51, 0x49, 0x45, 0x3E}},
    {'1', {0x00, 0x42, 0x7F, 0x40, 0x00}},
    {'2', {0x42, 0x61, 0x51, 0x49, 0x46}},
    {'3', {0x21, 0x41, 0x45, 0x4B, 0x31}},
    {'4', {0x18, 0x14, 0x12, 0x7F, 0x10}},
    {'5', {0x27, 0x51, 0x49, 0x49, 0x46}},
    {'6', {0x3E, 0x49, 0x49, 0x49, 0x36}},
    {'7', {0x01, 0x71, 0x09, 0x05, 0x03}},
    {'8', {0x36, 0x49, 0x49, 0x49, 0x36}},
    {'9', {0x32, 0x49, 0x49, 0x49, 0x3E}},
    {'A', {0x7E, 0x11, 0x11, 0x11, 0x7E}},
    {'B', {0x7F, 0x49, 0x49, 0x49, 0x36}},
    {'C', {0x3E, 0x41, 0x41, 0x41, 0x22}},
    {'D', {0x7F, 0x41, 0x41, 0x22, 0x1C}},
    {'E', {0x7F, 0x49, 0x49, 0x49, 0x41}},
    {'F', {0x7F, 0x09, 0x09, 0x09, 0x01}},
    {'G', {0x3E, 0x41, 0x49, 0x49, 0x3A}},
    {'H', {0x7F, 0x08, 0x08, 0x08, 0x7F}},
    {'I', {0x00, 0x41, 0x7F, 0x41, 0x00}},
    {'K', {0x7F, 0x08, 0x14, 0x22, 0x41}},
    {'L', {0x7F, 0x40, 0x40, 0x40, 0x40}},
    {'M', {0x7F, 0x02, 0x0C, 0x02, 0x7F}},
    {'N', {0x7F, 0x02, 0x04, 0x08, 0x7F}},
    {'O', {0x3E, 0x41, 0x41, 0x41, 0x3E}},
    {'P', {0x7F, 0x09, 0x09, 0x09, 0x06}},
    {'R', {0x7F, 0x09, 0x19, 0x29, 0x46}},
    {'S', {0x46, 0x49, 0x49, 0x49, 0x31}},
    {'T', {0x01, 0x01, 0x7F, 0x01, 0x01}},
    {'U', {0x3F, 0x40, 0x40, 0x40, 0x3F}},
    {'V', {0x1F, 0x20, 0x40, 0x20, 0x1F}},
    {'W', {0x3F, 0x40, 0x38, 0x40, 0x3F}},
};

const uint8_t kFontCount = sizeof(kFont) / sizeof(kFont[0]);

}  // namespace

OledDisplay::OledDisplay(int sda, int scl, uint8_t addr)
    : _sda(sda), _scl(scl), _addr(addr), _available(false) {
    memset(_buffer, 0, sizeof(_buffer));
}

const uint8_t *OledDisplay::glyphFor(char ch) {
    char up = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
    for (uint8_t i = 0; i < kFontCount; ++i) {
        if (kFont[i].ch == up) {
            return kFont[i].col;
        }
    }
    return kFont[0].col;  // 未知字符按空格处理
}

void OledDisplay::writeCommand(uint8_t cmd) {
    Wire.beginTransmission(_addr);
    Wire.write(0x00);  // 命令模式
    Wire.write(cmd);
    Wire.endTransmission();
}

bool OledDisplay::begin() {
    Wire.begin(_sda, _scl, 400000);

    Wire.beginTransmission(_addr);
    if (Wire.endTransmission() != 0) {
        _available = false;
        return false;
    }
    _available = true;

    // SSD1306 128x64 标准上电初始化序列。
    writeCommand(0xAE);  // display off
    writeCommand(0x20);
    writeCommand(0x00);  // horizontal addressing
    writeCommand(0xB0);
    writeCommand(0xC8);  // COM scan direction
    writeCommand(0x00);
    writeCommand(0x10);
    writeCommand(0x40);  // start line 0
    writeCommand(0x81);
    writeCommand(0xCF);  // contrast
    writeCommand(0xA1);  // segment remap
    writeCommand(0xA6);  // normal display
    writeCommand(0xA8);
    writeCommand(0x3F);  // multiplex 1/64
    writeCommand(0xD3);
    writeCommand(0x00);  // display offset
    writeCommand(0xD5);
    writeCommand(0x80);  // clock divide
    writeCommand(0xD9);
    writeCommand(0xF1);  // pre-charge
    writeCommand(0xDA);
    writeCommand(0x12);  // COM pins
    writeCommand(0xDB);
    writeCommand(0x40);  // VCOMH
    writeCommand(0x8D);
    writeCommand(0x14);  // charge pump enable
    writeCommand(0xAF);  // display on

    clear();
    refresh();
    return true;
}

void OledDisplay::clear() {
    memset(_buffer, 0, sizeof(_buffer));
}

void OledDisplay::setPixel(int x, int y, bool on) {
    if (x < 0 || x >= 128 || y < 0 || y >= 64) {
        return;
    }
    uint16_t idx = static_cast<uint16_t>(x) + (y / 8) * 128;
    if (on) {
        _buffer[idx] |= static_cast<uint8_t>(1 << (y & 7));
    } else {
        _buffer[idx] &= static_cast<uint8_t>(~(1 << (y & 7)));
    }
}

void OledDisplay::drawRect(int x, int y, int w, int h, bool fill) {
    for (int j = 0; j < h; ++j) {
        for (int i = 0; i < w; ++i) {
            if (fill || i == 0 || i == w - 1 || j == 0 || j == h - 1) {
                setPixel(x + i, y + j, true);
            }
        }
    }
}

void OledDisplay::drawBar(int x, int y, int w, int h, float fraction) {
    if (fraction < 0.0f) fraction = 0.0f;
    if (fraction > 1.0f) fraction = 1.0f;
    drawRect(x, y, w, h, false);
    int fillW = static_cast<int>((w - 2) * fraction);
    for (int i = 0; i < fillW; ++i) {
        for (int j = 1; j < h - 1; ++j) {
            setPixel(x + 1 + i, y + j, true);
        }
    }
}

void OledDisplay::drawChar(int x, int y, char ch, uint8_t scale) {
    if (scale == 0) scale = 1;
    const uint8_t *col = glyphFor(ch);
    for (uint8_t c = 0; c < 5; ++c) {
        uint8_t bits = col[c];
        for (uint8_t row = 0; row < 7; ++row) {
            if (bits & (1 << row)) {
                for (uint8_t sx = 0; sx < scale; ++sx) {
                    for (uint8_t sy = 0; sy < scale; ++sy) {
                        setPixel(x + c * scale + sx,
                                 y + row * scale + sy, true);
                    }
                }
            }
        }
    }
}

void OledDisplay::drawText(int x, int y, const String &text, uint8_t scale) {
    int cursor = x;
    const int advance = 6 * scale;
    for (unsigned int i = 0; i < text.length(); ++i) {
        drawChar(cursor, y, text[i], scale);
        cursor += advance;
        if (cursor > 128 - 6 * scale) break;  // 越界即停止
    }
}

void OledDisplay::refresh() {
    if (!_available) {
        return;
    }
    for (uint8_t page = 0; page < 8; ++page) {
        writeCommand(0xB0 + page);
        writeCommand(0x00);
        writeCommand(0x10);
        Wire.beginTransmission(_addr);
        Wire.write(0x40);  // 数据模式
        Wire.write(_buffer + page * 128, 128);
        Wire.endTransmission();
    }
}
