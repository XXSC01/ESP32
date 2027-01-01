#pragma once

#include <Arduino.h>

// 称重标定与去皮状态，使用 ESP32 Preferences（NVS）持久化。
// offset：去皮零点对应的原始码；factor：每克对应的原始码增量（counts/g）。
// 未校准时 factor <= 0，界面只显示原始码并提示 CAL。

class ScaleSettings {
public:
    void begin();
    void load();
    void save() const;

    // 以当前平均原始码作为零点去皮。
    void tare(long averagedRaw);

    // 用已知质量（克）标定；返回是否成功（跨度不足或质量非法时失败）。
    bool calibrate(long averagedRaw, float knownGrams, long minSpanCounts);

    void resetCalibration();  // 清除标定与去皮，恢复未校准状态

    long offset() const { return _offset; }
    float factor() const { return _factor; }
    bool calibrated() const { return _calibrated; }

    // 原始码 -> 克。未校准时返回 false，调用方应显示原始码。
    bool rawToGrams(long raw, float &grams) const;

private:
    long _offset = 0;
    float _factor = 0.0f;
    bool _calibrated = false;
};
