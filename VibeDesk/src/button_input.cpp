#include "button_input.h"
#include "config.h"

void ButtonInput::begin() {
    pinMode(VB_PIN_BUTTON, INPUT_PULLUP);
    stableState_ = digitalRead(VB_PIN_BUTTON);
    pressed_ = false;
    longFired_ = false;
    shortEvent_ = false;
    longEvent_ = false;
}

void ButtonInput::loop() {
    int raw = digitalRead(VB_PIN_BUTTON);
    uint32_t now = millis();

    if (raw != stableState_) {
        if (now - lastChangeMs_ >= VB_BUTTON_DEBOUNCE_MS) {
            stableState_ = raw;
            lastChangeMs_ = now;
        }
    }

    if (stableState_ == LOW) {  // active-low pressed
        if (!pressed_) {
            pressed_ = true;
            pressStartMs_ = now;
            longFired_ = false;
        }
        if (!longFired_ && now - pressStartMs_ >= VB_LONG_PRESS_MS) {
            longFired_ = true;
            longEvent_ = true;
        }
    } else {
        if (pressed_) {
            pressed_ = false;
            if (!longFired_) shortEvent_ = true;
        }
    }
}

bool ButtonInput::shortPress() {
    bool event = shortEvent_;
    shortEvent_ = false;
    return event;
}

bool ButtonInput::longPress() {
    bool event = longEvent_;
    longEvent_ = false;
    return event;
}
