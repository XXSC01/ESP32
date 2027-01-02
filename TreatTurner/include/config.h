#pragma once

#include <Arduino.h>

namespace treatturner {

constexpr int SERVO_PIN = 14;
constexpr int BUTTON_PIN = 27;
constexpr int LED_PIN = 2;

constexpr uint32_t SERIAL_BAUD = 115200;
constexpr uint32_t TELEMETRY_PERIOD_MS = 1000;
constexpr uint32_t BUTTON_DEBOUNCE_MS = 25;

constexpr float MIN_ANGLE_DEG = 5.0f;
constexpr float MAX_ANGLE_DEG = 175.0f;
constexpr float MIN_ANGLE_SPAN_DEG = 10.0f;
constexpr float DEFAULT_HOME_ANGLE_DEG = 12.0f;
constexpr float DEFAULT_DISPENSE_ANGLE_DEG = 78.0f;
constexpr float SERVO_SPEED_DEG_PER_SEC = 150.0f;
constexpr uint32_t OPEN_HOLD_MS = 220;
constexpr uint32_t MOVE_TIMEOUT_MS = 3000;

constexpr uint32_t SERVO_FREQUENCY_HZ = 50;
constexpr uint8_t SERVO_RESOLUTION_BITS = 16;
constexpr float SERVO_MIN_PULSE_US = 500.0f;
constexpr float SERVO_MAX_PULSE_US = 2500.0f;
constexpr float SERVO_PERIOD_US = 20000.0f;

constexpr const char* NVS_NAMESPACE = "treatturner";
constexpr const char* NVS_KEY_HOME = "home_angle";
constexpr const char* NVS_KEY_DISPENSE = "open_angle";
constexpr const char* NVS_KEY_COUNT = "count";

}  // namespace treatturner
