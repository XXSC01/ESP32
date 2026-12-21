#pragma once
#include <Arduino.h>
#include "tally_state.h"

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
