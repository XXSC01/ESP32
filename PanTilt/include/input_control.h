#pragma once
#include <Arduino.h>

enum class ButtonEvent : uint8_t {
    None = 0,
    YawLeft,
    YawRight,
    PitchUp,
    PitchDown,
    ResetCenter
};

// Debounced local button decoder. Each button produces one short-press event
// when released after a stable press; the reset button also supports a
// long-press center return.
class InputControl {
public:
    void begin();
    void loop();
    ButtonEvent event();

private:
    ButtonEvent decodeButton(int pin, ButtonEvent shortEvent, bool longEnabled);

    struct ButtonState {
        int pin;
        uint32_t stableSince = 0;
        bool pressed = false;
        bool longFired = false;
    };

    ButtonState yawLeft_;
    ButtonState yawRight_;
    ButtonState pitchUp_;
    ButtonState pitchDown_;
    ButtonState reset_;
    ButtonEvent pending_ = ButtonEvent::None;
};
