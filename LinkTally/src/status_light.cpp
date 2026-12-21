#include "status_light.h"
#include "config.h"

void StatusLight::begin() {
    pinR_ = LT_PIN_LED_R;
    pinG_ = LT_PIN_LED_G;
    pinB_ = LT_PIN_LED_B;
    if (pinR_ >= 0) pinMode(pinR_, OUTPUT);
    if (pinG_ >= 0) pinMode(pinG_, OUTPUT);
    if (pinB_ >= 0) pinMode(pinB_, OUTPUT);
    render(TallyState::Offline);
}

void StatusLight::writePin(int pin, bool on) const {
    if (pin < 0) return;
    digitalWrite(pin, on ? HIGH : LOW);
}

void StatusLight::render(TallyState state) {
    bool r = false, g = false, b = false;
    switch (state) {
        case TallyState::Available: g = true; break;
        case TallyState::Busy:      r = true; break;
        case TallyState::Away:       r = true; g = true; break;  // amber
        case TallyState::Offline:    b = true; break;
    }
    writePin(pinR_, r);
    writePin(pinG_, g);
    writePin(pinB_, b);
}
