#include "mic_sensor.h"
#include "config.h"
#include <math.h>

void MicSensor::begin() {
    analogReadResolution(ADC_RESOLUTION_BITS);
    analogSetPinAttenuation(MIC_ADC_PIN, ADC_11db);
    pinMode(MIC_ADC_PIN, INPUT);
}

uint16_t MicSensor::readSample() {
    return analogRead(MIC_ADC_PIN);
}

MicWindow MicSensor::readWindow() {
    MicWindow window;
    window.rms = 0.0f;
    window.mean = 0.0f;
    window.minValue = ADC_MAX_VALUE;
    window.maxValue = 0;
    window.fault = false;

    uint16_t samples[MIC_SAMPLES_PER_WINDOW];
    uint32_t sum = 0;

    for (int i = 0; i < MIC_SAMPLES_PER_WINDOW; ++i) {
        samples[i] = readSample();
        sum += samples[i];
        if (samples[i] < window.minValue) window.minValue = samples[i];
        if (samples[i] > window.maxValue) window.maxValue = samples[i];
    }

    window.mean = (float)sum / (float)MIC_SAMPLES_PER_WINDOW;

    double acc = 0.0;
    for (int i = 0; i < MIC_SAMPLES_PER_WINDOW; ++i) {
        double d = (double)samples[i] - (double)window.mean;
        acc += d * d;
    }
    window.rms = (float)sqrt(acc / (double)MIC_SAMPLES_PER_WINDOW);

    // Stuck-input detection: no swing across the whole window means the ADC
    // line is held fixed (disconnected module, short, or ADC fault).
    window.fault = ((uint16_t)(window.maxValue - window.minValue)) < 1;
    return window;
}
