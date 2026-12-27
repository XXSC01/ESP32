#pragma once
#include <Arduino.h>

enum class LedState : uint8_t {
    Idle = 0,
    Moving,
    AtLimit
};

// Simple onboard status LED. Blinking during motion; steady on when idle;
// short pulse when a button reaches the mechanical limit.
class StatusLed {
public:
    void begin();
    void setState(LedState state);
    void loop();

private:
    LedState state_ = LedState::Idle;
    uint32_t lastToggle_ = 0;
    bool ledOn_ = false;
};
