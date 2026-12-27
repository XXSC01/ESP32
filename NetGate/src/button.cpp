#include "button.h"
#include "config.h"

void GateButton::begin(uint8_t pin) {
    pin_ = pin;
    pinMode(pin_, INPUT_PULLUP);
    lastState_ = digitalRead(pin_);
    pressed_ = false;
    longFired_ = false;
    shortPressed_ = false;
    longPressed_ = false;
    pressStartMs_ = 0;
}

void GateButton::update() {
    bool state = digitalRead(pin_);
    if (state != lastState_) {
        delay(NG_BUTTON_DEBOUNCE_MS);
        state = digitalRead(pin_);
        lastState_ = state;
    }

    uint32_t now = millis();
    if (state == LOW) {
        if (!pressed_) {
            pressed_ = true;
            pressStartMs_ = now;
            longFired_ = false;
        } else if (!longFired_ &&
                   now - pressStartMs_ >= NG_BUTTON_LONG_PRESS_MS) {
            longFired_ = true;
            longPressed_ = true;
        }
    } else {
        if (pressed_) {
            pressed_ = false;
            if (!longFired_) shortPressed_ = true;
        }
    }
}

bool GateButton::takeShortPress() {
    bool value = shortPressed_;
    shortPressed_ = false;
    return value;
}

bool GateButton::takeLongPress() {
    bool value = longPressed_;
    longPressed_ = false;
    return value;
}
