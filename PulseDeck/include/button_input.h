#ifndef BUTTON_INPUT_H
#define BUTTON_INPUT_H

#include <Arduino.h>

class DeckButton {
public:
    void begin(int8_t pin);
    // Returns true on the release edge after a short press.
    bool shortPress();
    // Returns true once while held beyond LONG_PRESS_MS (held-down event).
    bool longPress();

private:
    int8_t pin_ = -1;
    int lastState_ = HIGH;
    int stableState_ = HIGH;
    unsigned long lastChangeMs_ = 0;
    unsigned long pressedSinceMs_ = 0;
    bool waitingRelease_ = false;
    bool longPressFired_ = false;
};

#endif // BUTTON_INPUT_H
