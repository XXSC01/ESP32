#include "motion_controller.h"
#include "config.h"

static int16_t mapTiltToSpeed(float angle, float threshold) {
    float absolute = fabs(angle);
    if (absolute < TILT_DEADZONE_DEG) return 0;
    if (absolute >= threshold) return 1000;
    return static_cast<int16_t>((absolute - TILT_DEADZONE_DEG) /
                                 (threshold - TILT_DEADZONE_DEG) * 1000.0f);
}

void MotionController::begin(MotorDriver *driver, SafetyMonitor *safety) {
    driver_ = driver;
    safety_ = safety;
    mode_ = CartMode::Calibration;
}

void MotionController::setMode(CartMode mode) {
    mode_ = mode;
    avoiding_ = false;
    avoidStartedAt_ = 0;
    brake();
}

void MotionController::brake() {
    if (driver_) driver_->stop();
}

MotionCommand MotionController::tiltManual(const ImuReading &imu) {
    MotionCommand cmd;
    if (!imu.valid) {
        cmd.active = false;
        return cmd;
    }

    int16_t forward = mapTiltToSpeed(imu.pitch, TILT_FORWARD_DEG);
    int16_t turn = mapTiltToSpeed(imu.roll, TILT_LEFT_DEG);

    // Positive pitch means forward tilt; negative pitch means backward tilt.
    int16_t drive = imu.pitch > 0.0f ? forward : -forward;
    // Positive roll means left tilt; steer left by slowing/stopping left side.
    int16_t steer = imu.roll > 0.0f ? turn : -turn;

    cmd.leftSpeed = clampSpeed(drive - steer);
    cmd.rightSpeed = clampSpeed(drive + steer);
    cmd.active = true;
    return cmd;
}

MotionCommand MotionController::cruise(const UltrasonicSensor &ultrasonic) {
    MotionCommand cmd;
    unsigned long now = millis();

    if (ultrasonic.obstacleDetected()) {
        if (!avoiding_) {
            avoiding_ = true;
            avoidStartedAt_ = now;
        }
    } else if (now - avoidStartedAt_ > AVOID_TURN_MS) {
        avoiding_ = false;
    }

    if (avoiding_) {
        // Turn right in place until avoidance window expires.
        cmd.leftSpeed = CRUISE_SPEED_DUTY;
        cmd.rightSpeed = -CRUISE_SPEED_DUTY;
    } else {
        cmd.leftSpeed = CRUISE_SPEED_DUTY;
        cmd.rightSpeed = CRUISE_SPEED_DUTY;
    }
    cmd.active = true;
    return cmd;
}

MotionCommand MotionController::update(const ImuReading &imu, const UltrasonicSensor &ultrasonic) {
    MotionCommand cmd;

    if (safety_ && safety_->state().anyFault()) {
        brake();
        cmd.active = false;
        return cmd;
    }

    switch (mode_) {
        case CartMode::Calibration:
            brake();
            cmd.active = false;
            break;
        case CartMode::TiltManual:
            cmd = tiltManual(imu);
            break;
        case CartMode::CruiseAvoidance:
            cmd = cruise(ultrasonic);
            break;
    }

    if (driver_ && cmd.active) {
        driver_->tankDrive(cmd.leftSpeed, cmd.rightSpeed);
    } else {
        brake();
    }
    return cmd;
}

int16_t MotionController::clampSpeed(int16_t value) {
    if (value > 1000) return 1000;
    if (value < -1000) return -1000;
    return value;
}
