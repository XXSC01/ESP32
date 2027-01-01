#pragma once

#include <Arduino.h>

// HX711 24 位称重 ADC 的极简位拨驱动（通道 A / 增益 128）。
// 不依赖第三方库：时序依据 HX711 数据手册，在关中断临界区内完成时钟读取，
// 避免 WiFi/系统中断造成的时钟抖动。

class Hx711Sensor {
public:
    Hx711Sensor(int dtPin, int sckPin, unsigned long timeoutUs);

    void begin();

    // 读取一次 24 位有符号原始码；传感器未就绪/超时返回 false。
    bool readRaw(long &value);

    // 连续采样 n 次取平均；若中途超时则返回已取得样本的平均值，
    // 并通过 ok 指示是否全部成功。n 至少为 1。
    long readAverage(uint8_t n, bool *ok = nullptr);

private:
    int _dtPin;
    int _sckPin;
    unsigned long _timeoutUs;
    bool _lastReady;
};
