#pragma once

// ---------------------------------------------------------------------------
// DeskClaw configuration
//
// A fully offline desktop dual-servo gripper terminal: one servo opens and
// closes the claw fingers, a second servo pitches the wrist. Buttons toggle
// the grip and step the wrist, an SSD1306 OLED shows the current pose, an RGB
// LED and a passive buzzer give feedback, and the serial port emits CSV
// telemetry. The project uses no Wi-Fi, Bluetooth, MQTT, ultrasonic ranger,
// IMU, motor driver H-bridge or closed-loop wheeled motion.
// ---------------------------------------------------------------------------

// Servo signal pins. Each signal wire drives one SG90-style servo; the servo
// power rail must be 5 V and GND shared with the ESP32.
#define DC_PIN_SERVO_GRIP       25
#define DC_PIN_SERVO_WRIST      26

// Control buttons. Each button connects the pin to GND; the internal pull-up
// is enabled. GPIO34-39 are input-only and have no pull-up, so they are not
// used.
#define DC_PIN_BTN_GRIP         4
#define DC_PIN_BTN_WRIST_UP     5
#define DC_PIN_BTN_WRIST_DOWN   18

// Common-cathode RGB LED: a HIGH level lights the corresponding channel.
#define DC_PIN_RGB_R            13
#define DC_PIN_RGB_G            14
#define DC_PIN_RGB_B            19

// Passive buzzer control pin (digital on/off, non-blocking beep scheduler).
#define DC_PIN_BUZZER           27

// SSD1306 OLED I2C bus.
#define DC_PIN_I2C_SDA          21
#define DC_PIN_I2C_SCL          22

// Grip servo target angles in degrees. Open = fingers apart, Shut = fingers
// together. Keep the installed claw bracket inside this mechanical range.
#define DC_GRIP_OPEN_ANGLE      110
#define DC_GRIP_SHUT_ANGLE      45

// Wrist pitch range and resting center.
#define DC_WRIST_MIN            30
#define DC_WRIST_MAX            150
#define DC_WRIST_CENTER         90
#define DC_WRIST_STEP           10

// Servo PWM: 50 Hz, 10-bit duty resolution, 544-2400 us pulse window.
#define DC_SERVO_FREQ_HZ        50
#define DC_SERVO_RES_BITS       10
#define DC_SERVO_MIN_US         544
#define DC_SERVO_MAX_US         2400
#define DC_SERVO_PERIOD_US      20000

// Smooth motion: current angle moves toward target by this many degrees per
// servo update tick.
#define DC_MOTION_STEP_DEG      2
#define DC_SERVO_UPDATE_MS      20

// Button debounce window.
#define DC_DEBOUNCE_MS          20

// Serial telemetry period (milliseconds) and baud rate.
#define DC_TELEMETRY_MS         250
#define DC_SERIAL_BAUD          115200

// SSD1306 display geometry and I2C address.
#define DC_OLED_ADDR            0x3C
#define DC_OLED_WIDTH           128
#define DC_OLED_HEIGHT          64
