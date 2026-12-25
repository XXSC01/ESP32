#include "feedback_panel.h"
#include "config.h"

void FeedbackPanel::begin() {
    pinMode(DC_PIN_RGB_R, OUTPUT);
    pinMode(DC_PIN_RGB_G, OUTPUT);
    pinMode(DC_PIN_RGB_B, OUTPUT);
    pinMode(DC_PIN_BUZZER, OUTPUT);

    setRgb(0, 0, 0);
    digitalWrite(DC_PIN_BUZZER, LOW);
    beepEndMs_ = 0;
}

void FeedbackPanel::setRgb(uint8_t r, uint8_t g, uint8_t b) {
    digitalWrite(DC_PIN_RGB_R, r > 0 ? HIGH : LOW);
    digitalWrite(DC_PIN_RGB_G, g > 0 ? HIGH : LOW);
    digitalWrite(DC_PIN_RGB_B, b > 0 ? HIGH : LOW);
}

void FeedbackPanel::beepFor(uint16_t ms) {
    beepEndMs_ = millis() + ms;
}

void FeedbackPanel::update(const GripperModel& model) {
    // Colour: amber while any servo is moving; green when open at rest;
    // red when shut at rest.
    if (model.moving()) {
        setRgb(255, 160, 0);
    } else if (model.gripState() == GripState::Open) {
        setRgb(0, 200, 0);
    } else {
        setRgb(200, 0, 0);
    }

    // Beeps: longer on grip toggle, short tick on wrist step.
    if (model.gripChanged()) {
        beepFor(80);
    }
    if (model.wristChanged()) {
        beepFor(30);
    }

    const bool buzzerOn = millis() < beepEndMs_;
    digitalWrite(DC_PIN_BUZZER, buzzerOn ? HIGH : LOW);
}
