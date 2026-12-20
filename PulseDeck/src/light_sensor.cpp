#include "light_sensor.h"
#include "config.h"

void LightSensor::begin() {
    pinMode(LDR_ADC_PIN, INPUT);
    analogReadResolution(12);
    smoothed_ = analogRead(LDR_ADC_PIN);
    level_ = LightLevel::Medium;
    fault_ = false;
}

void LightSensor::update() {
    uint16_t value = analogRead(LDR_ADC_PIN);
    samples_[sampleIndex_] = value;
    sampleIndex_ = (sampleIndex_ + 1) % LDR_SAMPLE_COUNT;
    if (filled_ < LDR_SAMPLE_COUNT) filled_++;

    uint32_t sum = 0;
    for (uint8_t i = 0; i < filled_; i++) sum += samples_[i];
    smoothed_ = filled_ ? uint16_t(sum / filled_) : smoothed_;

    // ADC out of range or stuck near rails marks a wiring/sample fault.
    fault_ = (smoothed_ < 20 || smoothed_ > 4090);

    if (fault_) {
        level_ = LightLevel::Dark; // safe: keep output dim
    } else if (smoothed_ < LDR_LOW_THRESHOLD) {
        level_ = LightLevel::Dark;
    } else if (smoothed_ > LDR_HIGH_THRESHOLD) {
        level_ = LightLevel::Bright;
    } else {
        level_ = LightLevel::Medium;
    }
}
