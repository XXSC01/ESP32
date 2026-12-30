#pragma once

#include <Arduino.h>

// ---------------------------------------------------------------------------
// LedIndicator: non-blocking status LED.
//   Idle    - steady off
//   Moving  - slow blink while the carriage travels
//   AtLimit - steady on when the target rests against a limit switch
//   Fault   - fast blink on a detected fault
// ---------------------------------------------------------------------------

enum class LedState : uint8_t {
    Idle = 0,
    Moving,
    AtLimit,
    Fault
};

class LedIndicator {
public:
    void begin();
    void setState(LedState state);
    void loop();

private:
    LedState _state = LedState::Idle;
    unsigned long _lastToggleMs = 0;
    bool _on = false;
};
