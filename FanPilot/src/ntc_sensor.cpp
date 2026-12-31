#include "ntc_sensor.h"
#include "config.h"

void NtcSensor::begin() {
    analogReadResolution(12);  // 0..4095
    analogSetPinAttenuation(FP_PIN_NTC_ADC, ADC_11db);  // full 0..3.3 V range
}

void NtcSensor::update() {
    const uint32_t now = millis();
    if (now - lastSampleMs_ < FP_NTC_SAMPLE_MS) {
        return;
    }
    lastSampleMs_ = now;

    uint32_t sum = 0;
    for (int i = 0; i < FP_NTC_SAMPLES; ++i) {
        sum += static_cast<uint32_t>(analogRead(FP_PIN_NTC_ADC));
    }
    const uint16_t adc = static_cast<uint16_t>(sum / FP_NTC_SAMPLES);
    lastAdc_ = adc;

    // Reject divider shorts / opens before doing the log conversion.
    if (adc < 12 || adc > 4083) {
        valid_ = false;
        return;
    }

    // R_ntc = R_fixed * (ADC_MAX / ADC - 1), because the NTC is the lower leg.
    const float rNtc =
        FP_NTC_R_FIXED_OHM * (FP_NTC_ADC_MAX / static_cast<float>(adc) - 1.0f);
    if (rNtc <= 0.0f) {
        valid_ = false;
        return;
    }

    // Simplified Steinhart-Hart (B-value) equation.
    const float invT = 1.0f / 298.15f +
                       logf(rNtc / FP_NTC_R0_OHM) / FP_NTC_B_VALUE;
    const float tC = 1.0f / invT - 273.15f;

    if (tC < -40.0f || tC > 125.0f) {
        valid_ = false;
        return;
    }

    if (!valid_) {
        filteredC_ = tC;
        valid_ = true;
    } else {
        filteredC_ = filteredC_ * (1.0f - FP_TEMP_FILTER_ALPHA) +
                     tC * FP_TEMP_FILTER_ALPHA;
    }
}
