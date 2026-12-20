#include "button_input.h"
#include "config.h"

void DeckButton::begin(int8_t pin) {
    pin_ = pin;
    if (pin_ < 0) return;
    pinMode(pin_, INPUT_PULLUP);
    lastState_ = digitalRead(pin_);
    stableState_ = lastState_;
    lastChangeMs_ = millis();
    waitingRelease_ = false;
    longPressFired_ = false;
}

bool DeckButton::shortPress() {
    if (pin_ < 0) return false;
    int raw = digitalRead(pin_);
    unsigned long now = millis();

    if (raw != lastState_) {
        lastState_ = raw;
        lastChangeMs_ = now;
    }
    if (now - lastChangeMs_ >= BUTTON_DEBOUNCE_MS && lastState_ != stableState_) {
        stableState_ = lastState_;
    }

    if (stableState_ == LOW) {
        waitingRelease_ = true;
        if (pressedSinceMs_ == 0) pressedSinceMs_ = now;
        return false;
    }

    if (waitingRelease_) {
        waitingRelease_ = false;
        bool wasLong = longPressFired_;
        longPressFired_ = false;
        pressedSinceMs_ = 0;
        return !wasLong; // short press only when long press did not fire
    }
    return false;
}

bool DeckButton::longPress() {
    if (pin_ < 0) return false;
    if (stableState_ == LOW && !longPressFired_ && pressedSinceMs_ > 0 &&
        millis() - pressedSinceMs_ >= LONG_PRESS_MS) {
        longPressFired_ = true;
        return true;
    }
    return false;
}
