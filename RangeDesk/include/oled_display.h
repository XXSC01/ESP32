#pragma once

#include <Arduino.h>
#include "distance_metrics.h"

// 自绘 SSD1306 128x64 OLED 驱动：原始 I2C 寄存器操作，内置精简 5x7 点阵字体，
// 不依赖第三方图形库。帧缓冲驻留 RAM，绘制完成后一次性刷新到屏。
class OledDisplay {
public:
    void begin();
    void clear();

    // 第 1 页：当前距离大字 + 距离分区条形图 + 报警/故障状态。
    void renderPage1(const DistanceMetrics &metrics);
    // 第 2 页：最小/最大距离、有效采样数、报警与故障状态。
    void renderPage2(const DistanceMetrics &metrics);

private:
    void command(uint8_t c);
    void writeBuffer();
    void drawChar(uint8_t x, uint8_t page, char c);
    void drawString(uint8_t x, uint8_t page, const char *str);
    void drawBar(uint8_t x, uint8_t page, uint8_t width, uint8_t height, uint8_t ratio);
    void setPixel(uint8_t col, uint8_t row, bool on);

    uint8_t _fb[128 * 8];
};
