#ifndef BUTTON_INPUT_H
#define BUTTON_INPUT_H

#include <Arduino.h>

class ChannelButton {
public:
    void begin(int8_t pin);
    // Returns true once on a confirmed short press.
    bool pressed();

private:
    int8_t pin_ = -1;
    int lastState_ = HIGH;
    int stableState_ = HIGH;
    unsigned long lastChange_ = 0;
    bool waitingRelease_ = false;
};

#endif // BUTTON_INPUT_H
