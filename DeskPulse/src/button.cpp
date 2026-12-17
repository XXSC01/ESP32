#include "button.h"
#include "config.h"

void ButtonHandler::begin() {
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    lastState_ = digitalRead(PIN_BUTTON);
    stableState_ = lastState_;
    lastChange_ = millis();
    waitingRelease_ = false;
}

bool ButtonHandler::pressed() {
    int raw = digitalRead(PIN_BUTTON);
    unsigned long now = millis();

    // Track raw changes; only accept a new stable state after debounce.
    if (raw != lastState_) {
        lastState_ = raw;
        lastChange_ = now;
    }
    if (now - lastChange_ >= BUTTON_DEBOUNCE_MS && lastState_ != stableState_) {
        stableState_ = lastState_;
    }

    // Active-low: press pulls to LOW. Confirm on release after press.
    if (stableState_ == LOW && !waitingRelease_) {
        waitingRelease_ = true;
        return false;
    }
    if (stableState_ == HIGH && waitingRelease_) {
        waitingRelease_ = false;
        return true;
    }
    return false;
}
