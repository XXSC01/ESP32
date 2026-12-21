#pragma once
#include <Arduino.h>

class OledDisplay {
public:
    bool begin();
    void clear();
    void fillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool on);
    void show();

private:
    uint8_t buffer_[128 * 64 / 8];
    bool ready_ = false;
    void command(uint8_t c);
    void setPixel(uint8_t x, uint8_t y, bool on);
};
