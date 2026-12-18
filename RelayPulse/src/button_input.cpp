#include "button_input.h"
#include "config.h"

void ChannelButton::begin(int8_t pin) {
    pin_ = pin;
    if (pin_ < 0) return;
    pinMode(pin_, INPUT_PULLUP);
    lastState_ = digitalRead(pin_);
    stableState_ = lastState_;
    lastChange_ = millis();
    waitingRelease_ = false;
}

bool ChannelButton::pressed() {
    if (pin_ < 0) return false;

    int raw = digitalRead(pin_);
    unsigned long now = millis();

    if (raw != lastState_) {
        lastState_ = raw;
        lastChange_ = now;
    }
    if (now - lastChange_ >= BUTTON_DEBOUNCE_MS && lastState_ != stableState_) {
        stableState_ = lastState_;
    }

    // Active-low: press pulls to LOW; confirm on release.
    if (stableState_ == LOW) {
        waitingRelease_ = true;
        return false;
    }
    if (waitingRelease_) {
        waitingRelease_ = false;
        return true;
    }
    return false;
}
