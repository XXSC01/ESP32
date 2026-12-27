#include "relay_channel.h"
#include "config.h"

void RelayChannel::begin(uint8_t pin, bool activeLow, uint8_t index) {
    pin_ = pin;
    index_ = index;
    activeLow_ = activeLow;
    on_ = false;
    timerEndMs_ = 0;
    pinMode(pin_, OUTPUT);
    applyOutput();
}

void RelayChannel::setOn(bool on, uint32_t timedSeconds) {
    on_ = on;
    if (on_ && timedSeconds > 0) {
        timerEndMs_ = millis() + (uint32_t)timedSeconds * 1000UL;
    } else {
        timerEndMs_ = 0;
    }
    applyOutput();
}

void RelayChannel::toggle() {
    setOn(!on_, 0);
}

void RelayChannel::restore(bool on) {
    on_ = on;
    timerEndMs_ = 0;
    applyOutput();
}

void RelayChannel::update() {
    if (!on_ || timerEndMs_ == 0) return;
    if ((int32_t)(millis() - timerEndMs_) >= 0) {
        on_ = false;
        timerEndMs_ = 0;
        applyOutput();
    }
}

uint32_t RelayChannel::remainingMs() const {
    if (!on_ || timerEndMs_ == 0) return 0;
    int32_t remaining = (int32_t)timerEndMs_ - (int32_t)millis();
    return remaining > 0 ? (uint32_t)remaining : 0;
}

void RelayChannel::applyOutput() const {
    uint8_t level;
    if (activeLow_) {
        level = on_ ? LOW : HIGH;
    } else {
        level = on_ ? HIGH : LOW;
    }
    digitalWrite(pin_, level);
}
