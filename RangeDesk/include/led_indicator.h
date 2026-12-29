#pragma once

#include <Arduino.h>

// 非阻塞状态 LED：正常熄灭；接近报警按高频闪烁；传感器故障按低频闪烁。
class LedIndicator {
public:
    explicit LedIndicator(int pin);

    void begin();
    void setAlarm(bool active);
    void setFault(bool active);
    void update();

private:
    int      _pin;
    bool     _alarm;
    bool     _fault;
    uint32_t _lastToggle;
    bool     _ledOn;
};
