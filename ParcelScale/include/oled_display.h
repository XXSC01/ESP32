#pragma once

#include <Arduino.h>

// 极简 SSD1306 128x64 I2C 驱动（无第三方库）。
// 内部维护 1KB 页帧缓冲，所有绘制先写缓冲，refresh() 一次性提交。
// 仅包含本工程用到的大写字母、数字与少量标点的 5x7 点阵。

class OledDisplay {
public:
    OledDisplay(int sda, int scl, uint8_t addr);

    bool begin();  // 探测并初始化；无应答返回 false
    void clear();
    void refresh();

    void setPixel(int x, int y, bool on);
    void drawRect(int x, int y, int w, int h, bool fill);
    void drawBar(int x, int y, int w, int h, float fraction);  // fraction 0~1
    void drawChar(int x, int y, char ch, uint8_t scale);
    void drawText(int x, int y, const String &text, uint8_t scale);

private:
    int _sda;
    int _scl;
    uint8_t _addr;
    bool _available;
    uint8_t _buffer[128 * 64 / 8];

    void writeCommand(uint8_t cmd);
    static const uint8_t *glyphFor(char ch);
};
