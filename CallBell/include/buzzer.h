#pragma once
#include <Arduino.h>

// Non-blocking active buzzer: repeats a short beep while the alarm (pending
// call and not muted) condition is active. All timing is handled in loop();
// the caller never delays.
class Buzzer {
public:
    void     begin();
    void     setActive(bool active);
    void     loop();

private:
    bool     active_ = false;
    bool     beepOn_ = false;
    uint32_t lastSwitchMs_ = 0;

    void write(bool on);
};
