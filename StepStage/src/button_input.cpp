#include "button_input.h"
#include "config.h"

void ButtonInput::initChannel(Channel& ch, uint8_t pin) {
    ch.pin = pin;
    pinMode(pin, INPUT_PULLUP);
    ch.stableHigh = true;
    ch.lastHigh = true;
    ch.lastChangeMs = 0;
    ch.pressed = false;
}

void ButtonInput::begin() {
    initChannel(_plus, SS_PIN_BTN_PLUS);
    initChannel(_minus, SS_PIN_BTN_MINUS);
    initChannel(_home, SS_PIN_BTN_HOME);
}

bool ButtonInput::readChannel(Channel& ch) {
    bool high = digitalRead(ch.pin) == HIGH;
    unsigned long now = millis();

    if (high != ch.lastHigh) {
        ch.lastHigh = high;
        ch.lastChangeMs = now;
    }
    if (high != ch.stableHigh && now - ch.lastChangeMs >= SS_DEBOUNCE_MS) {
        ch.stableHigh = high;
    }
    return ch.stableHigh;
}

void ButtonInput::loop() {
    auto sample = [&](Channel& ch, ButtonEvent event) {
        bool high = readChannel(ch);
        if (high) {
            ch.pressed = false;
        } else if (!ch.pressed) {
            ch.pressed = true;
            if (_pending == ButtonEvent::None) {
                _pending = event;
            }
        }
    };

    sample(_plus, ButtonEvent::Plus);
    sample(_minus, ButtonEvent::Minus);
    sample(_home, ButtonEvent::Home);
}

ButtonEvent ButtonInput::event() {
    ButtonEvent ev = _pending;
    _pending = ButtonEvent::None;
    return ev;
}
