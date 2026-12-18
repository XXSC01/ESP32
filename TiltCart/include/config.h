#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// Motor driver pins: DRV8833/TB6612 style direction pairs.
#define MOTOR_LEFT_A_PIN    25
#define MOTOR_LEFT_B_PIN    26
#define MOTOR_RIGHT_A_PIN   32
#define MOTOR_RIGHT_B_PIN   33
#define MOTOR_PWM_FREQ      20000
#define MOTOR_PWM_RESOLUTION 10   // 0..1023 duty range
#define MOTOR_MAX_DUTY      768    // conservative top speed

// HC-SR04 ultrasonic sensor.
#define ULTRA_TRIG_PIN      14
#define ULTRA_ECHO_PIN      12
#define ULTRA_TIMEOUT_US    30000UL
#define OBSTACLE_DISTANCE_CM 25.0f
#define OBSTACLE_SAMPLES    2

// I2C shared by MPU6050 and SSD1306.
#define USE_OLED            true
#define I2C_SDA_PIN         21
#define I2C_SCL_PIN         22
#define MPU6050_ADDR        0x68
#define OLED_ADDR           0x3C
#define SCREEN_WIDTH        128
#define SCREEN_HEIGHT       64

// Buttons: active-low, internal pull-up.
#define BUTTON_MODE_PIN     4
#define BUTTON_CALIB_PIN    5
#define BUTTON_BRAKE_PIN    18
#define BUTTON_DEBOUNCE_MS  30

// Buzzer.
#define BUZZER_PIN          13

// IMU angle thresholds, degrees.
#define TILT_FORWARD_DEG    12.0f
#define TILT_BACKWARD_DEG   12.0f
#define TILT_LEFT_DEG       12.0f
#define TILT_RIGHT_DEG      12.0f
#define TILT_DEADZONE_DEG   4.0f

// Cruise behavior.
#define CRUISE_SPEED_DUTY   380
#define AVOID_TURN_MS       650
#define SENSOR_STABLE_MS    200

#endif // CONFIG_H
