#pragma once
#include <Arduino.h>

// Status LED: solid on when monitoring normally, blinking while an alarm is
// active. Timing is non-blocking inside loop().
class LedIndicator {
public:
    void begin();
    void setAlarm(bool alarm);
    void loop();

private:
    bool     alarm_ = false;
    bool     state_ = false;
    uint32_t lastToggleMs_ = 0;
};
