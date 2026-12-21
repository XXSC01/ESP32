#pragma once
#include <Arduino.h>

class IndoorSensor {
public:
    bool begin();
    bool read(float& tempC, int& lightPct);
    bool fault() const { return fault_; }

private:
    bool fault_ = false;
};
