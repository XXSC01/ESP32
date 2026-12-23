#pragma once
#include <Arduino.h>

// Local visual status of the terminal.
enum class RgbState : uint8_t {
    Idle       = 0,   // queue empty: steady green
    Pending    = 1,   // one or more calls waiting: flashing red
    Answered   = 2    // short confirmation after an acknowledge: blue pulse
};

class RgbIndicator {
public:
    void     begin();
    void     setState(RgbState state);
    void     loop();

private:
    RgbState state_ = RgbState::Idle;
    uint32_t lastToggleMs_ = 0;
    bool     flashOn_ = false;

    void writeColor(uint8_t r, uint8_t g, uint8_t b);
};
