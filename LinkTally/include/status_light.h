#pragma once
#include <Arduino.h>
#include "tally_state.h"

// RGB status LED driver. Each presence state maps to a fixed colour;
// pins that are set to -1 in config.h are ignored.
class StatusLight {
public:
    void begin();
    void render(TallyState state);

private:
    int pinR_ = -1;
    int pinG_ = -1;
    int pinB_ = -1;
    void writePin(int pin, bool on) const;
};
