#pragma once

#include <Arduino.h>

// Reads an NTC thermistor wired as the lower leg of a resistor divider:
//
//   3.3V ---[ 10k fixed ]---+--- GPIO34 (ADC1)
//                            |
//                           [ NTC 100k ]
//                            |
//                           GND
//
// The raw ADC is averaged and converted with the simplified B-value equation.
// Invalid readings (open/short circuit or out-of-range temperature) are
// reported through valid() while the last good filtered value is retained.
class NtcSensor {
public:
    void begin();

    // Periodic non-blocking sampling. Call every loop iteration.
    void update();

    float temperatureC() const { return filteredC_; }
    bool valid() const { return valid_; }
    uint16_t rawAdc() const { return lastAdc_; }

private:
    uint32_t lastSampleMs_ = 0;
    uint16_t lastAdc_ = 0;
    float filteredC_ = 0.0f;
    bool valid_ = false;
};
