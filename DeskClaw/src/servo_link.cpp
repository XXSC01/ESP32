#include "servo_link.h"
#include "config.h"
#include <esp32-hal-ledc.h>

uint32_t ServoLink::angleToDuty(int angle) {
    int a = angle;
    if (a < 0) a = 0;
    if (a > 180) a = 180;

    const uint32_t span = DC_SERVO_MAX_US - DC_SERVO_MIN_US;
    const uint32_t pulseUs = DC_SERVO_MIN_US +
        (static_cast<uint32_t>(a) * span) / 180U;

    const uint32_t dutyMax = (1UL << DC_SERVO_RES_BITS) - 1UL;
    return (pulseUs * dutyMax) / DC_SERVO_PERIOD_US;
}

bool ServoLink::begin() {
    ready_ = ledcAttach(DC_PIN_SERVO_GRIP, DC_SERVO_FREQ_HZ, DC_SERVO_RES_BITS) &&
             ledcAttach(DC_PIN_SERVO_WRIST, DC_SERVO_FREQ_HZ, DC_SERVO_RES_BITS);
    return ready_;
}

void ServoLink::writeGrip(int angle) {
    if (ready_) {
        ledcWrite(DC_PIN_SERVO_GRIP, angleToDuty(angle));
    }
}

void ServoLink::writeWrist(int angle) {
    if (ready_) {
        ledcWrite(DC_PIN_SERVO_WRIST, angleToDuty(angle));
    }
}
