#include "tachometer.h"
#include "config.h"

void Tachometer::begin() {
    pinMode(FP_PIN_FAN_TACH, INPUT_PULLUP);
    lastWindowMs_ = millis();
    attachInterruptArg(FP_PIN_FAN_TACH, &Tachometer::isrTrampoline, this, RISING);
}

void IRAM_ATTR Tachometer::isrTrampoline(void* arg) {
    static_cast<Tachometer*>(arg)->onEdge();
}

void IRAM_ATTR Tachometer::onEdge() {
    ++pulses_;
}

void Tachometer::update() {
    const uint32_t now = millis();
    const uint32_t elapsed = now - lastWindowMs_;
    if (elapsed < FP_TACH_WINDOW_MS) {
        return;
    }

    // A 32-bit aligned volatile read is atomic on the ESP32; no critical
    // section is needed for a single word.
    const uint32_t total = pulses_;
    const uint32_t delta = total - lastWindowPulses_;
    lastWindowPulses_ = total;
    lastWindowMs_ = now;

    if (elapsed == 0) {
        return;
    }
    const float seconds = static_cast<float>(elapsed) / 1000.0f;
    const float revolutions =
        static_cast<float>(delta) / FP_TACH_PPR;
    rpm_ = static_cast<uint32_t>(revolutions / seconds * 60.0f + 0.5f);
}
