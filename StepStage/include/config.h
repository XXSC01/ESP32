#pragma once

// ---------------------------------------------------------------------------
// StepStage configuration
//
// A local single-axis stepper positioning stage. A 28BYJ-48 stepper driven
// through a ULN2003 board moves a carriage between two mechanical limit
// switches. Buttons jog the target position in fixed increments; the home
// button returns the carriage to the home switch, where the position counter
// is reset to zero. The last position is persisted in NVS.
//
// The project has no Wi-Fi, no servo PWM, no H-bridge DC motor driver, no
// ultrasonic ranger, no IMU and no display dependency.
// ---------------------------------------------------------------------------

// ULN2003 driver phase outputs (IN1..IN4). All four are ordinary GPIO outputs.
#define SS_PIN_IN1          13
#define SS_PIN_IN2          12
#define SS_PIN_IN3          14
#define SS_PIN_IN4          27

// Limit switches. Connect switch between pin and GND; the pin uses an internal
// pull-up. GPIO34 / GPIO35 are input-only, which matches switch inputs.
#define SS_PIN_HOME_SWITCH  34
#define SS_PIN_FAR_SWITCH   35

// Control buttons. Connect between pin and GND; internal pull-up, active low.
#define SS_PIN_BTN_PLUS     26
#define SS_PIN_BTN_MINUS    25
#define SS_PIN_BTN_HOME     33

// Onboard status LED. Set to -1 when the board has no usable onboard LED.
#define SS_PIN_STATUS_LED    2

// Software travel range in half-steps. 28BYJ-48 has a high reduction ratio;
// keep the carriage travel shorter than the physical rail in the wiring.
#define SS_POS_MIN           0
#define SS_POS_MAX        4000

// One button jog moves the target by this many half-steps.
#define SS_JOG_STEPS       200

// Time between two stepper phase steps (milliseconds). Smaller values run
// faster but may lose torque; raise it if the motor stalls under load.
#define SS_STEP_INTERVAL_MS  8

// Button debounce and long-press timing.
#define SS_DEBOUNCE_MS      20
#define SS_LONG_PRESS_MS   700

// Switch debounce window (milliseconds) before a switch level counts as hit.
#define SS_SWITCH_DEBOUNCE_MS 15

// Serial telemetry period (milliseconds) and baud rate.
#define SS_TELEMETRY_MS    250
#define SS_SERIAL_BAUD   115200

// NVS namespace and preference keys.
#define SS_NVS_NAMESPACE "stepstage"
#define SS_NVS_POS_KEY   "pos"
