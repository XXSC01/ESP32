#pragma once

#include <Arduino.h>

// 单按键消抖 + 短按/长按识别。硬件为内部上拉、按下接地（低电平有效）。
// 短按在松开时判定；长按在按住达到阈值时立即触发一次，避免等待松开。

class ButtonInput {
public:
    ButtonInput(int pin, unsigned long debounceMs, unsigned long longPressMs);

    void begin();
    void update();

    bool consumeShortPress();
    bool consumeLongPress();

private:
    int _pin;
    unsigned long _debounceMs;
    unsigned long _longPressMs;

    bool _stableLevel;     // 消抖后的当前电平（HIGH=未按）
    bool _lastRaw;
    unsigned long _lastChangeMs;
    unsigned long _pressStartMs;
    bool _longFired;

    bool _shortEvent;
    bool _longEvent;
};
