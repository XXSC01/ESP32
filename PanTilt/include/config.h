#pragma once

// ---------------------------------------------------------------------------
// PanTilt configuration
//
// A local two-axis servo positioning platform. Buttons move the yaw and
// pitch servos toward their target angles; the servo driver smooths the
// motion, clamps the mechanical range, and persists the last target angles
// in NVS. The project has no Wi-Fi, motor-driver H-bridge, ultrasonic
// ranger, IMU or display dependency.
// ---------------------------------------------------------------------------

// Servo signal pins. Each pin drives one servo signal wire through the
// common 5V servo power rail; GND must be shared with the ESP32.
#define PT_PIN_YAW_SERVO    25
#define PT_PIN_PITCH_SERVO  26

// Control buttons. Buttons connect the pin to GND and use the internal
// pull-up. GPIO34-39 are input-only and have no internal pull-up, so they
// are not used here.
#define PT_PIN_YAW_LEFT     4
#define PT_PIN_YAW_RIGHT    5
#define PT_PIN_PITCH_UP     18
#define PT_PIN_PITCH_DOWN   19
#define PT_PIN_RESET        13

// Onboard status LED. Set to -1 when the board has no usable onboard LED.
#define PT_PIN_STATUS_LED   2

// Mechanical angle range in degrees. SG90-style servos normally accept
// 0-180 degrees; keep the installed pan/tilt brackets inside this range.
#define PT_ANGLE_MIN        0
#define PT_ANGLE_MAX      180
#define PT_ANGLE_CENTER    90

// One button press changes the target by this many degrees.
#define PT_BUTTON_STEP     10

// Servo PWM: 50 Hz, 10-bit duty resolution.
#define PT_SERVO_FREQ_HZ   50
#define PT_SERVO_RES_BITS  10
#define PT_SERVO_MIN_US   544
#define PT_SERVO_MAX_US  2400
#define PT_SERVO_PERIOD_US 20000

// Smooth motion: current angle moves toward target by this many degrees per
// servo update. Smaller values produce slower, quieter motion.
#define PT_MOTION_STEP      2
#define PT_SERVO_UPDATE_MS  20

// Button debounce and long-press timing.
#define PT_DEBOUNCE_MS      20
#define PT_LONG_PRESS_MS   700

// Serial telemetry period (milliseconds) and baud rate.
#define PT_TELEMETRY_MS    250
#define PT_SERIAL_BAUD   115200

// NVS namespace and preference keys.
#define PT_NVS_NAMESPACE   "pantilt"
#define PT_NVS_YAW_KEY     "yaw"
#define PT_NVS_PITCH_KEY   "pitch"
