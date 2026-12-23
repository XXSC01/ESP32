#include "button_input.h"
#include "config.h"

void ButtonInput::begin(int pin) {
    pin_ = pin;
    pinMode(pin_, INPUT_PULLUP);
    lastLevel_ = HIGH;
}

void ButtonInput::loop() {
    bool level = digitalRead(pin_);
    uint32_t now = millis();

    if (level != lastLevel_) {
        if (now - lastChangeMs_ < CB_BUTTON_DEBOUNCE_MS) return;
        lastChangeMs_ = now;
        lastLevel_ = level;

        if (level == LOW) {
            pressed_ = true;
            longFired_ = false;
            pressStartMs_ = now;
        } else {
            if (pressed_ && !longFired_) shortPending_ = true;
            pressed_ = false;
        }
    }

    if (pressed_ && !longFired_ && now - pressStartMs_ >= CB_LONG_PRESS_MS) {
        longFired_ = true;
        longPending_ = true;
    }
}

bool ButtonInput::shortPress() {
    bool v = shortPending_;
    shortPending_ = false;
    return v;
}

bool ButtonInput::longPress() {
    bool v = longPending_;
    longPending_ = false;
    return v;
}
