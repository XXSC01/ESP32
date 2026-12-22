#pragma once
#include <Arduino.h>

// Active buzzer driver. Emits periodic short beeps while the alarm is armed;
// the beep schedule is non-blocking. Mute filtering is applied by main before
// arming the buzzer.
class Buzzer {
public:
    void begin();
    void setAlarm(bool alarm);
    void loop();

private:
    bool     alarm_ = false;
    bool     beeping_ = false;
    uint32_t beepStartMs_ = 0;
    uint32_t nextBeepMs_ = 0;
};
