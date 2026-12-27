#include "servo_platform.h"
#include "config.h"
#include <esp32-hal-ledc.h>

uint32_t ServoPlatform::angleToDuty(int angle) const {
    int clamped = angle;
    if (clamped < PT_ANGLE_MIN) clamped = PT_ANGLE_MIN;
    if (clamped > PT_ANGLE_MAX) clamped = PT_ANGLE_MAX;

    uint32_t span = PT_SERVO_MAX_US - PT_SERVO_MIN_US;
    uint32_t pulseUs = PT_SERVO_MIN_US +
        (static_cast<uint32_t>(clamped - PT_ANGLE_MIN) * span) /
        (PT_ANGLE_MAX - PT_ANGLE_MIN);

    const uint32_t dutyMax = (1UL << PT_SERVO_RES_BITS) - 1UL;
    return (pulseUs * dutyMax) / PT_SERVO_PERIOD_US;
}

bool ServoPlatform::begin() {
    ready_ = ledcAttach(PT_PIN_YAW_SERVO, PT_SERVO_FREQ_HZ, PT_SERVO_RES_BITS) &&
             ledcAttach(PT_PIN_PITCH_SERVO, PT_SERVO_FREQ_HZ, PT_SERVO_RES_BITS);
    return ready_;
}

void ServoPlatform::update(const AngleModel& model) {
    if (!ready_) return;

    uint32_t now = millis();
    if (now - lastUpdate_ < PT_SERVO_UPDATE_MS) return;
    lastUpdate_ = now;

    ledcWrite(PT_PIN_YAW_SERVO, angleToDuty(model.currentYaw()));
    ledcWrite(PT_PIN_PITCH_SERVO, angleToDuty(model.currentPitch()));
}
