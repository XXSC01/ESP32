#pragma once

#include <Arduino.h>

// 防抖按键：短按触发页面切换；长按清零统计。事件以回调方式上报。
class ButtonInput {
public:
    explicit ButtonInput(int pin);

    void begin();
    void update();

    bool shortPressed() const { return _shortEvent; }
    bool longPressed()  const { return _longEvent; }

    // 读取后清除事件标志。
    void clearEvents();

private:
    int      _pin;
    bool     _stableState;
    bool     _lastRaw;
    uint32_t _debounceStart;
    uint32_t _pressStart;
    bool     _longFired;
    bool     _shortEvent;
    bool     _longEvent;
};
