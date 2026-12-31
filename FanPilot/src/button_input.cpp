#include "button_input.h"
#include "config.h"

void ButtonInput::begin() {
    pinMode(FP_PIN_BUTTON, INPUT_PULLUP);
    lastRaw_ = digitalRead(FP_PIN_BUTTON);
    stableLevel_ = lastRaw_;
    debounceSinceMs_ = millis();
}

void ButtonInput::update() {
    const uint32_t now = millis();
    const int raw = digitalRead(FP_PIN_BUTTON);

    if (raw != lastRaw_) {
        lastRaw_ = raw;
        debounceSinceMs_ = now;
    }

    if ((now - debounceSinceMs_ >= FP_DEBOUNCE_MS) && raw != stableLevel_) {
        stableLevel_ = raw;
        if (stableLevel_ == LOW) {
            pressStartMs_ = now;
            longFired_ = false;
        } else if (!longFired_ &&
                   (now - pressStartMs_ < FP_LONG_PRESS_MS)) {
            pending_ = ButtonEvent::ShortPress;
        }
    }

    if (stableLevel_ == LOW && !longFired_ &&
        (now - pressStartMs_ >= FP_LONG_PRESS_MS)) {
        longFired_ = true;
        pending_ = ButtonEvent::LongPress;
    }
}

ButtonEvent ButtonInput::consume() {
    const ButtonEvent event = pending_;
    pending_ = ButtonEvent::None;
    return event;
}
