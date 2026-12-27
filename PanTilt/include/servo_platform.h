#pragma once
#include <Arduino.h>
#include "angle_model.h"

// Drives two servos through ESP32 LEDC PWM. The platform receives the angle
// model, lets the model step current angles toward targets, and converts the
// current angles to servo duty cycles.
class ServoPlatform {
public:
    bool begin();
    void update(const AngleModel& model);
    bool ready() const { return ready_; }

private:
    uint32_t angleToDuty(int angle) const;

    bool ready_ = false;
    uint32_t lastUpdate_ = 0;
};
