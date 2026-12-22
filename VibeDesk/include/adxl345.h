#pragma once
#include <Arduino.h>

// Minimal ADXL345 driver over I2C. Polled readings only; interrupt pins are
// not used. Reports acceleration in g and keeps a fault flag for the panel.
class Adxl345 {
public:
    bool begin();
    bool readSample(float& ax, float& ay, float& az);
    bool fault() const { return fault_; }

private:
    bool writeReg(uint8_t reg, uint8_t value);
    bool readReg(uint8_t reg, uint8_t& value);
    bool fault_ = false;
};
