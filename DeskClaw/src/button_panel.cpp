#include "button_panel.h"
#include "config.h"

uint8_t ButtonPanel::pinFor(ButtonId id) {
    switch (id) {
        case ButtonId::Grip:      return DC_PIN_BTN_GRIP;
        case ButtonId::WristUp:   return DC_PIN_BTN_WRIST_UP;
        case ButtonId::WristDown:  return DC_PIN_BTN_WRIST_DOWN;
        default:                  return DC_PIN_BTN_GRIP;
    }
}

void ButtonPanel::begin() {
    for (uint8_t i = 0; i < kCount; ++i) {
        const ButtonId id = static_cast<ButtonId>(i);
        pinMode(pinFor(id), INPUT_PULLUP);
        pressed_[i] = false;
        stableLevel_[i] = true;  // released: pin reads HIGH with pull-up
        lastChangeMs_[i] = 0;
        initialized_[i] = false;
    }
}

void ButtonPanel::poll() {
    const uint32_t now = millis();
    for (uint8_t i = 0; i < kCount; ++i) {
        const ButtonId id = static_cast<ButtonId>(i);
        const bool held = (digitalRead(pinFor(id)) == LOW);

        if (!initialized_[i]) {
            stableLevel_[i] = held;
            lastChangeMs_[i] = now;
            initialized_[i] = true;
            continue;
        }

        if (held != stableLevel_[i]) {
            // Level bouncing: wait until it has stayed stable for the
            // debounce window before accepting the new level.
            if (now - lastChangeMs_[i] >= DC_DEBOUNCE_MS) {
                stableLevel_[i] = held;
                lastChangeMs_[i] = now;
                if (held) {
                    pressed_[i] = true;  // falling edge = button press
                }
            }
        } else {
            lastChangeMs_[i] = now;
        }
    }
}

bool ButtonPanel::consume(ButtonId id) {
    const uint8_t i = static_cast<uint8_t>(id);
    if (pressed_[i]) {
        pressed_[i] = false;
        return true;
    }
    return false;
}
