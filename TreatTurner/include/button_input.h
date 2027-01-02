#pragma once

#include <Arduino.h>

class ButtonInput {
public:
    ButtonInput(int pin, unsigned long debounceMs);

    void begin();
    void update();
    bool consumeShortPress();

private:
    int _pin;
    unsigned long _debounceMs;
    bool _stableLevel;
    bool _lastRaw;
    unsigned long _lastChangeMs;
    unsigned long _pressStartMs;
    bool _shortEvent;
};
