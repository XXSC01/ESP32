#include "touch_matrix.h"
#include "config.h"

void TouchMatrix::begin() {
    pinMode(TOUCH_SCL_PIN, OUTPUT);
    pinMode(TOUCH_SDO_PIN, INPUT_PULLUP);
    digitalWrite(TOUCH_SCL_PIN, LOW);
    rawMask_ = 0;
    pressedMask_ = 0;
    lastMask_ = 0;
    newPress_ = -1;
    heldKey_ = -1;
}

uint16_t TouchMatrix::readRaw() {
    uint16_t mask = 0;
    // TTP229 2-wire serial: one clock pulse per key, sample SDO on each step.
    for (uint8_t i = 0; i < TOUCH_KEY_COUNT; i++) {
        digitalWrite(TOUCH_SCL_PIN, HIGH);
        delayMicroseconds(10);
        bool level = digitalRead(TOUCH_SDO_PIN);
        bool active = TOUCH_ACTIVE_LOW ? (level == LOW) : (level == HIGH);
        mask <<= 1;
        if (active) mask |= 1;
        digitalWrite(TOUCH_SCL_PIN, LOW);
        delayMicroseconds(10);
    }
    return mask;
}

void TouchMatrix::update() {
    newPress_ = -1;
    uint16_t raw = readRaw();
    unsigned long now = millis();

    if (raw != lastMask_) {
        lastMask_ = raw;
        lastChangeMs_ = now;
    }

    // Debounce: accept the raw state only after it has been stable.
    if (now - lastChangeMs_ >= TOUCH_DEBOUNCE_MS) {
        pressedMask_ = raw;
    }

    heldKey_ = -1;
    for (int8_t i = 0; i < TOUCH_KEY_COUNT; i++) {
        bool down = (pressedMask_ >> i) & 1;
        bool wasDown = (rawMask_ >> i) & 1;
        if (down && !wasDown) newPress_ = i;
        if (down) heldKey_ = i;
    }
    rawMask_ = pressedMask_;
}

bool TouchMatrix::isPressed(uint8_t key) const {
    if (key >= TOUCH_KEY_COUNT) return false;
    return (pressedMask_ >> key) & 1;
}
