#include "button.h"
#include "config.h"

void TallyButton::begin(int8_t pin) {
    pin_ = pin;
    if (pin_ < 0) return;
    pinMode(pin_, INPUT_PULLUP);
    stableLevel_ = digitalRead(pin_);
    rawLevel_ = stableLevel_;
    lastChangeMs_ = millis();
    longPressFired_ = false;
    shortEvent_ = false;
    longEvent_ = false;
}

void TallyButton::update() {
    if (pin_ < 0) return;
    int raw = digitalRead(pin_);
    uint32_t now = millis();

    if (raw != stableLevel_) {
        if (now - lastChangeMs_ >= LT_DEBOUNCE_MS) {
            stableLevel_ = raw;
            lastChangeMs_ = now;
            if (stableLevel_ == LOW) {
                // Button pressed: start hold tracking.
                longPressFired_ = false;
            } else {
                // Released: a release without a long press is a short press.
                if (!longPressFired_) shortEvent_ = true;
                longPressFired_ = false;
            }
        }
    } else if (stableLevel_ == LOW && !longPressFired_ &&
               now - lastChangeMs_ >= LT_LONG_PRESS_MS) {
        longPressFired_ = true;
        longEvent_ = true;
    }
    rawLevel_ = raw;
}

bool TallyButton::takeShortPress() {
    bool v = shortEvent_;
    shortEvent_ = false;
    return v;
}

bool TallyButton::takeLongPress() {
    bool v = longEvent_;
    longEvent_ = false;
    return v;
}
