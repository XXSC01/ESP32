#pragma once
#include <Arduino.h>

// Debounced push button. shortPress() reports the release edge of a brief
// press; longPress() reports once while the button is held past the long
// press threshold. Both events are consumed by the caller.
class ButtonInput {
public:
    void begin();
    void loop();
    bool shortPress();
    bool longPress();

private:
    bool     stableState_ = HIGH;
    bool     pressed_ = false;
    bool     longFired_ = false;
    bool     shortEvent_ = false;
    bool     longEvent_ = false;
    uint32_t lastChangeMs_ = 0;
    uint32_t pressStartMs_ = 0;
};
