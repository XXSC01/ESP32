#include "motor_driver.h"
#include "config.h"

void MotorDriver::begin() {
    pinMode(TR_PIN_L_IN1, OUTPUT);
    pinMode(TR_PIN_L_IN2, OUTPUT);
    pinMode(TR_PIN_R_IN1, OUTPUT);
    pinMode(TR_PIN_R_IN2, OUTPUT);
    stop();
}

void MotorDriver::driveSide(int in1, int in2, bool forward, bool reverse) {
    digitalWrite(in1, forward ? HIGH : LOW);
    digitalWrite(in2, reverse ? HIGH : LOW);
}

void MotorDriver::forward() {
    driveSide(TR_PIN_L_IN1, TR_PIN_L_IN2, true, false);
    driveSide(TR_PIN_R_IN1, TR_PIN_R_IN2, true, false);
}

void MotorDriver::backward() {
    driveSide(TR_PIN_L_IN1, TR_PIN_L_IN2, false, true);
    driveSide(TR_PIN_R_IN1, TR_PIN_R_IN2, false, true);
}

void MotorDriver::pivotLeft() {
    driveSide(TR_PIN_L_IN1, TR_PIN_L_IN2, false, true);
    driveSide(TR_PIN_R_IN1, TR_PIN_R_IN2, true, false);
}

void MotorDriver::pivotRight() {
    driveSide(TR_PIN_L_IN1, TR_PIN_L_IN2, true, false);
    driveSide(TR_PIN_R_IN1, TR_PIN_R_IN2, false, true);
}

void MotorDriver::stop() {
    driveSide(TR_PIN_L_IN1, TR_PIN_L_IN2, false, false);
    driveSide(TR_PIN_R_IN1, TR_PIN_R_IN2, false, false);
}
