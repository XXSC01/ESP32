#include "safety_monitor.h"
#include "config.h"

void SafetyMonitor::begin() {
    state_ = SafetyState{};
}

void SafetyMonitor::update(const ImuReading &imu, const UltrasonicSensor &ultrasonic, bool brakeButton) {
    state_.brakeRequested = brakeButton;
    state_.imuFault = !imu.valid;
    state_.ultrasonicFault = false; // HC-SR04 timeout is handled as an unvalidated sample.
    state_.obstacle = ultrasonic.obstacleDetected();
}
