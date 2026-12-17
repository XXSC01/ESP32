#ifndef BUTTON_H
#define BUTTON_H

#include <Arduino.h>

class ButtonHandler {
public:
    void begin();
    // Returns true on a confirmed short press (debounced).
    bool pressed();

private:
    int lastState_ = HIGH;
    int stableState_ = HIGH;
    unsigned long lastChange_ = 0;
    bool waitingRelease_ = false;
};

#endif // BUTTON_H
