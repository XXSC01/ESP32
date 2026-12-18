#ifndef SAFETY_MONITOR_H
#define SAFETY_MONITOR_H

#include <Arduino.h>
#include "imu_holder.h"
#include "ultrasonic.h"

enum class CartMode : uint8_t {
    Calibration = 0,
    TiltManual = 1,
    CruiseAvoidance = 2
};

struct SafetyState {
    bool brakeRequested = false;
    bool imuFault = false;
    bool ultrasonicFault = false;
    bool obstacle = false;
    bool anyFault() const { return brakeRequested || imuFault || ultrasonicFault; }
};

class SafetyMonitor {
public:
    void begin();
    void update(const ImuReading &imu, const UltrasonicSensor &ultrasonic, bool brakeButton);
    const SafetyState &state() const { return state_; }
    void requestBrake() { state_.brakeRequested = true; }

private:
    SafetyState state_;
};

#endif // SAFETY_MONITOR_H
