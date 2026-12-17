#include "button.h"
#include "config.h"

void ButtonHandler::begin() {
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    lastState_ = digitalRead(PIN_BUTTON);
}

bool ButtonHandler::pressed() {
    int state = digitalRead(PIN_BUTTON);
    unsigned long now = millis();

    if (state != lastState_) {
        if (now - lastChange_ >= BUTTON_DEBOUNCE_MS) {
            lastChange_ = now;
            lastState_ = state;
        }
    }

    // Active-low: press pulls to LOW. Confirm on release after press.
    if (state == LOW && !waitingRelease_) {
        waitingRelease_ = true;
        return false;
    }
    if (state == HIGH && waitingRelease_) {
        waitingRelease_ = false;
        return true;
    }
    return false;
}
