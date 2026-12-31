#pragma once

// ---------------------------------------------------------------------------
// FanPilot configuration
//
// A LAN-connected thermal PWM fan controller. An external NTC thermistor
// measures the ambient temperature; the firmware drives a PWM fan through a
// logic-level MOSFET, counts fan tachometer pulses for an RPM reading, and
// exposes a local web panel plus HTTP/UDP APIs. Three modes are supported:
// off, manual duty and closed-loop auto thermal regulation.
//
// The project uses only the Arduino-ESP32 core (WiFi / WebServer / UDP /
// Preferences / LEDC). No third-party library is required.
// ---------------------------------------------------------------------------

// Wi-Fi credentials. Edit before building. The device stays usable offline
// through the local button; network features simply remain disconnected.
#define FP_WIFI_SSID        "YOUR_WIFI_SSID"
#define FP_WIFI_PASSWORD    "YOUR_WIFI_PASSWORD"
#define FP_DEVICE_NAME      "fanpilot-01"
#define FP_HOSTNAME         "fanpilot"

// --- Hardware pins (esp32dev) ---------------------------------------------

// PWM output to the gate of a logic-level MOSFET / fan driver module.
#define FP_PIN_FAN_PWM      25

// Fan tachometer input (open-drain pulse train); internal pull-up enabled.
#define FP_PIN_FAN_TACH     26

// NTC divider analog input. GPIO34 is ADC1_CH6 and works while Wi-Fi is active.
#define FP_PIN_NTC_ADC      34

// Mode cycle / long-press button, active low, internal pull-up.
#define FP_PIN_BUTTON       4

// Status LED (offline = fast blink, cooling = slow blink, fault = solid).
#define FP_PIN_STATUS_LED   2

// --- NTC thermistor (100k B=3950, fixed 10k divider to 3.3 V) -------------

#define FP_NTC_R0_OHM       100000.0f
#define FP_NTC_B_VALUE     3950.0f
#define FP_NTC_R_FIXED_OHM  10000.0f
#define FP_NTC_ADC_MAX      4095.0f
#define FP_NTC_VCC          3.3f
#define FP_NTC_SAMPLES      8
#define FP_NTC_SAMPLE_MS   100
#define FP_TEMP_FILTER_ALPHA 0.25f   // EMA smoothing factor (0..1)

// --- PWM fan output ---------------------------------------------------------

// Typical 4-pin PC fan PWM frequency is 25 kHz; a MOSFET-driven 2-wire fan also
// works at this frequency. 8-bit duty resolution.
#define FP_PWM_FREQ_HZ      25000
#define FP_PWM_RES_BITS     8
#define FP_PWM_MAX_DUTY     255

// --- Tachometer -------------------------------------------------------------

// Pulses per revolution. Most 4-pin PC fans emit 2 pulses per revolution.
#define FP_TACH_PPR         2.0f
#define FP_TACH_WINDOW_MS   1000

// --- Thermal auto mode ------------------------------------------------------

#define FP_TARGET_TEMP_C    26.0f   // desired room temperature
#define FP_HYSTESIS_C       1.0f     // hysteresis band around target
#define FP_FULL_BAND_C      3.0f     // extra error that maps to 100% duty
#define FP_MIN_RUN_DUTY    30       // minimum duty while cooling (%)
#define FP_MAX_DUTY         100
#define FP_SLEW_PER_SEC     12.0f   // duty ramp rate (%/s) to avoid abrupt jumps
#define FP_DUTY_STEP_PERCENT 5      // unused by firmware, documented for tools

// --- Button timing ----------------------------------------------------------

#define FP_DEBOUNCE_MS      30
#define FP_LONG_PRESS_MS    1200

// --- LED patterns -----------------------------------------------------------

#define FP_LED_SLOW_MS      600
#define FP_LED_FAST_MS      150

// --- Network ---------------------------------------------------------------

#define FP_HTTP_PORT        80
#define FP_UDP_BROADCAST_PORT 50030  // device -> LAN status broadcasts
#define FP_UDP_COMMAND_PORT   50031  // LAN -> device command datagrams
#define FP_UDP_PERIOD_MS    2000
#define FP_WIFI_RETRY_MS    5000

// --- Serial telemetry -------------------------------------------------------

#define FP_SERIAL_BAUD      115200
#define FP_TELEMETRY_MS     500

// --- NVS persistence --------------------------------------------------------

#define FP_NVS_NAMESPACE    "fanpilot"
#define FP_NVS_MODE_KEY     "mode"
#define FP_NVS_DUTY_KEY     "duty"
#define FP_NVS_TEMP_KEY     "target"
