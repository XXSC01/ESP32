#ifndef MOTION_CONTROLLER_H
#define MOTION_CONTROLLER_H

#include <Arduino.h>
#include "imu_holder.h"
#include "ultrasonic.h"
#include "motor_driver.h"
#include "safety_monitor.h"

struct MotionCommand {
    int16_t leftSpeed = 0;   // -1000..1000
    int16_t rightSpeed = 0;
    bool active = false;
};

class MotionController {
public:
    void begin(MotorDriver *driver, SafetyMonitor *safety);
    void setMode(CartMode mode);
    CartMode mode() const { return mode_; }
    MotionCommand update(const ImuReading &imu, const UltrasonicSensor &ultrasonic);
    void brake();

private:
    MotorDriver *driver_ = nullptr;
    SafetyMonitor *safety_ = nullptr;
    CartMode mode_ = CartMode::Calibration;
    unsigned long avoidStartedAt_ = 0;
    bool avoiding_ = false;

    MotionCommand tiltManual(const ImuReading &imu);
    MotionCommand cruise(const UltrasonicSensor &ultrasonic);
    static int16_t clampSpeed(int16_t value);
};

#endif // MOTION_CONTROLLER_H
