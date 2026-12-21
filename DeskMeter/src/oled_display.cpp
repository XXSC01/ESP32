#include "oled_display.h"
#include "config.h"
#include <Wire.h>
#include <string.h>

bool OledDisplay::begin() {
    Wire.begin(DM_PIN_I2C_SDA, DM_PIN_I2C_SCL);

    static const uint8_t initSequence[] = {
        0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00, 0x40,
        0x8D, 0x14, 0x20, 0x00, 0xA1, 0xC8, 0xDA, 0x12,
        0x81, 0xCF, 0xA4, 0xA6, 0xAF
    };
    for (uint8_t c : initSequence) command(c);

    ready_ = true;
    clear();
    show();
    return ready_;
}

void OledDisplay::command(uint8_t c) {
    Wire.beginTransmission(DM_OLED_ADDR);
    Wire.write(0x00);
    Wire.write(c);
    Wire.endTransmission();
}

void OledDisplay::setPixel(uint8_t x, uint8_t y, bool on) {
    if (x >= DM_OLED_WIDTH || y >= DM_OLED_HEIGHT) return;
    uint8_t page = y >> 3;
    uint8_t bit = y & 0x07;
    uint16_t idx = x + static_cast<uint16_t>(page) * DM_OLED_WIDTH;
    if (on) buffer_[idx] |= static_cast<uint8_t>(1 << bit);
    else    buffer_[idx] &= static_cast<uint8_t>(~(1 << bit));
}

void OledDisplay::clear() {
    memset(buffer_, 0, sizeof(buffer_));
}

void OledDisplay::fillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool on) {
    for (uint8_t yy = 0; yy < h; ++yy) {
        for (uint8_t xx = 0; xx < w; ++xx) {
            setPixel(x + xx, y + yy, on);
        }
    }
}

void OledDisplay::show() {
    if (!ready_) return;
    command(0x21);
    command(0x00);
    command(DM_OLED_WIDTH - 1);
    command(0x22);
    command(0x00);
    command(7);

    Wire.beginTransmission(DM_OLED_ADDR);
    Wire.write(0x40);
    Wire.write(buffer_, sizeof(buffer_));
    Wire.endTransmission();
}
