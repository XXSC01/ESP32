/*
 * TiltCart - ESP32 IMU/ultrasonic differential-drive obstacle-avoidance cart.
 *
 * Modes: calibration zero-bias, tilt manual, cruise avoidance. Buttons and the
 * motion controller share the same safety output layer. No Wi-Fi/LAN control.
 */

#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "button_input.h"
#include "motor_driver.h"
#include "imu_holder.h"
#include "ultrasonic.h"
#include "safety_monitor.h"
#include "motion_controller.h"
#include "display_ui.h"

static CartButton modeButton;
static CartButton calibButton;
static CartButton brakeButton;

static MotorDriver motors;
static ImuHolder imu;
static UltrasonicSensor ultrasonic;
static SafetyMonitor safety;
static MotionController motion;
static DisplayPanel panel;

static CartMode nextModeAfterCalib = CartMode::TiltManual;

static void beep(bool enabled) {
    if (enabled) digitalWrite(BUZZER_PIN, HIGH);
    else digitalWrite(BUZZER_PIN, LOW);
}

static void cycleMode() {
    switch (motion.mode()) {
        case CartMode::Calibration:
            motion.setMode(nextModeAfterCalib);
            break;
        case CartMode::TiltManual:
            nextModeAfterCalib = CartMode::CruiseAvoidance;
            motion.setMode(CartMode::CruiseAvoidance);
            break;
        case CartMode::CruiseAvoidance:
            nextModeAfterCalib = CartMode::TiltManual;
            motion.setMode(CartMode::TiltManual);
            break;
    }
}

void setup() {
    Serial.begin(115200);
    delay(100);

    pinMode(BUZZER_PIN, OUTPUT);
    beep(false);

    modeButton.begin(BUTTON_MODE_PIN);
    calibButton.begin(BUTTON_CALIB_PIN);
    brakeButton.begin(BUTTON_BRAKE_PIN);

    motors.begin();
    ultrasonic.begin();
    safety.begin();
    motion.begin(&motors, &safety);
    panel.begin();

    imu.begin();
    motion.setMode(CartMode::Calibration);

    Serial.println("[TiltCart] started.");
}

void loop() {
    ImuReading imuReading = imu.read();
    float distance = ultrasonic.readDistanceCm();
    (void)distance;

    // E-stop stays active while the button is held; release clears it.
    bool brakeHeld = brakeButton.isHeld();
    safety.update(imuReading, ultrasonic, brakeHeld);

    if (calibButton.pressed()) {
        motion.setMode(CartMode::Calibration);
        imu.calibrateZero();
    }
    if (modeButton.pressed()) {
        cycleMode();
    }
    if (brakeHeld) {
        motion.brake();
        safety.requestBrake();
    }

    MotionCommand cmd = motion.update(imuReading, ultrasonic);
    beep(safety.state().anyFault() || ultrasonic.obstacleDetected());
    panel.render(motion.mode(), cmd, imuReading, ultrasonic, safety.state());

    // CSV-like telemetry: mode, pitch, roll, distance, left, right, fault.
    Serial.print((int)motion.mode());
    Serial.print(',');
    Serial.print(imuReading.pitch, 2);
    Serial.print(',');
    Serial.print(imuReading.roll, 2);
    Serial.print(',');
    Serial.print(ultrasonic.readDistanceCm(), 1);
    Serial.print(',');
    Serial.print(cmd.leftSpeed);
    Serial.print(',');
    Serial.print(cmd.rightSpeed);
    Serial.print(',');
    Serial.println(safety.state().anyFault() ? 1 : 0);

    delay(10);
}
