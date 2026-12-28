#pragma once

#include <Arduino.h>

// Raw acoustic measurement for one sampling window.
struct MicWindow {
    float rms;          // AC-coupled RMS amplitude in raw ADC counts
    float mean;         // DC bias level (ADC counts)
    uint16_t minValue;  // smallest sample in the window
    uint16_t maxValue;  // largest sample in the window
    bool fault;         // true when the ADC looks stuck or the window failed
};

// Electret microphone ADC front end. Samples a fixed-size window, removes the
// DC bias, and reports the RMS amplitude plus a stuck-input fault flag.
class MicSensor {
public:
    void begin();
    MicWindow readWindow();

private:
    uint16_t readSample();
};
