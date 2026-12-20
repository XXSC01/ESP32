#ifndef LIGHT_SENSOR_H
#define LIGHT_SENSOR_H

#include <Arduino.h>
#include "config.h"

enum class LightLevel : uint8_t {
    Dark = 0,
    Medium = 1,
    Bright = 2
};

class LightSensor {
public:
    void begin();
    void update();
    LightLevel level() const { return level_; }
    uint16_t rawValue() const { return smoothed_; }
    bool sensorFault() const { return fault_; }

private:
    uint16_t samples_[LDR_SAMPLE_COUNT] = {};
    uint8_t sampleIndex_ = 0;
    uint8_t filled_ = 0;
    uint16_t smoothed_ = 0;
    LightLevel level_ = LightLevel::Medium;
    bool fault_ = false;
};

#endif // LIGHT_SENSOR_H
