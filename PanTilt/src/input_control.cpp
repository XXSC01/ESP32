#include "input_control.h"
#include "config.h"

void InputControl::begin() {
    yawLeft_.pin   = PT_PIN_YAW_LEFT;
    yawRight_.pin  = PT_PIN_YAW_RIGHT;
    pitchUp_.pin   = PT_PIN_PITCH_UP;
    pitchDown_.pin = PT_PIN_PITCH_DOWN;
    reset_.pin     = PT_PIN_RESET;

    const int pins[] = {
        yawLeft_.pin, yawRight_.pin, pitchUp_.pin,
        pitchDown_.pin, reset_.pin
    };
    for (int pin : pins) {
        pinMode(pin, INPUT_PULLUP);
    }
}

ButtonEvent InputControl::decodeButton(int pin, ButtonEvent shortEvent, bool longEnabled) {
    ButtonState* state = nullptr;
    if (pin == yawLeft_.pin) state = &yawLeft_;
    else if (pin == yawRight_.pin) state = &yawRight_;
    else if (pin == pitchUp_.pin) state = &pitchUp_;
    else if (pin == pitchDown_.pin) state = &pitchDown_;
    else state = &reset_;

    bool level = digitalRead(pin) == LOW;  // active-low
    uint32_t now = millis();

    if (level != state->pressed) {
        state->stableSince = now;
        state->pressed = level;
        state->longFired = false;
    }

    if (now - state->stableSince < PT_DEBOUNCE_MS) return ButtonEvent::None;

    if (state->pressed && longEnabled && !state->longFired &&
        now - state->stableSince >= PT_LONG_PRESS_MS) {
        state->longFired = true;
        return ButtonEvent::ResetCenter;
    }

    if (!state->pressed && state->longFired) {
        state->longFired = false;
        return ButtonEvent::None;
    }

    if (!state->pressed && now - state->stableSince >= PT_DEBOUNCE_MS) {
        if (!state->longFired) return shortEvent;
    }
    return ButtonEvent::None;
}

void InputControl::loop() {
    pending_ = ButtonEvent::None;

    ButtonEvent e;
    e = decodeButton(PT_PIN_YAW_LEFT, ButtonEvent::YawLeft, false);
    if (e != ButtonEvent::None) pending_ = e;

    e = decodeButton(PT_PIN_YAW_RIGHT, ButtonEvent::YawRight, false);
    if (e != ButtonEvent::None) pending_ = e;

    e = decodeButton(PT_PIN_PITCH_UP, ButtonEvent::PitchUp, false);
    if (e != ButtonEvent::None) pending_ = e;

    e = decodeButton(PT_PIN_PITCH_DOWN, ButtonEvent::PitchDown, false);
    if (e != ButtonEvent::None) pending_ = e;

    e = decodeButton(PT_PIN_RESET, ButtonEvent::ResetCenter, true);
    if (e != ButtonEvent::None) pending_ = e;
}

ButtonEvent InputControl::event() {
    ButtonEvent result = pending_;
    pending_ = ButtonEvent::None;
    return result;
}
