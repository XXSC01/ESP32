#pragma once

#include <Arduino.h>

// ---------------------------------------------------------------------------
// ButtonInput: three active-low buttons with debounce. Each channel reports a
// short-press event once per press; long-press timing is reserved for future
// use and does not emit a repeat event.
// ---------------------------------------------------------------------------

enum class ButtonEvent : uint8_t {
    None = 0,
    Plus,
    Minus,
    Home
};

class ButtonInput {
public:
    void begin();
    void loop();
    ButtonEvent event();

private:
    struct Channel {
        uint8_t pin;
        bool stableHigh;
        bool lastHigh;
        unsigned long lastChangeMs;
        bool pressed;
    };

    Channel _plus;
    Channel _minus;
    Channel _home;
    ButtonEvent _pending = ButtonEvent::None;

    void initChannel(Channel& ch, uint8_t pin);
    bool readChannel(Channel& ch);
};
