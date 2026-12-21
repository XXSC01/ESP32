#pragma once

// ---------------------------------------------------------------------------
// TinyRacer configuration
//
// A two-wheel-drive robot car: an H-bridge drives the left/right motors, an
// HC-SR04 ultrasonic sensor feeds obstacle avoidance, and UDP packets carry
// remote teleop commands inbound and telemetry outbound.
// ---------------------------------------------------------------------------

#define TR_WIFI_SSID      "your-wifi-ssid"
#define TR_WIFI_PASSWORD  "your-wifi-password"
#define TR_DEVICE_NAME    "tinyracer-01"

// Motor driver H-bridge inputs (one pair per wheel).
#define TR_PIN_L_IN1      18
#define TR_PIN_L_IN2      19
#define TR_PIN_R_IN1      22
#define TR_PIN_R_IN2      23

// HC-SR04 ultrasonic sensor.
#define TR_PIN_TRIG       13
#define TR_PIN_ECHO       12
#define TR_AVOID_CM       25.0F

// Auto-avoidance timing (milliseconds).
#define TR_REVERSE_MS     600
#define TR_TURN_MS        600

// Network.
#define TR_UDP_COMMAND_PORT    50002
#define TR_UDP_TELEMETRY_PORT  50003
#define TR_TELEMETRY_INTERVAL_MS 2000
#define TR_RECONNECT_INTERVAL_MS 10000
