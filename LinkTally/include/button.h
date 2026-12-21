#pragma once
#include <Arduino.h>

class TallyButton {
public:
    void begin(int8_t pin);
    void update();
    bool takeShortPress();
    bool takeLongPress();

private:
    int8_t pin_ = -1;
    int stableLevel_ = HIGH;
    int rawLevel_ = HIGH;
    uint32_t lastChangeMs_ = 0;
    bool longPressFired_ = false;
    bool shortEvent_ = false;
    bool longEvent_ = false;
};
