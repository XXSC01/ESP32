#pragma once

// ---------------------------------------------------------------------------
// PresenceDesk configuration
//
// Offline local occupancy panel: a PIR motion sensor drives a presence /
// away state machine, dwell time and event counters are kept in non-volatile
// storage, and an SSD1306 OLED plus an RGB LED report the state locally.
//
// Scope: digital PIR input, presence state, dwell timing, history counters,
// OLED pages, RGB feedback, button clear, NVS persistence, serial CSV.
// No WiFi, MQTT, motor, servo, ultrasonic, IMU, temperature or light sensing.
// ---------------------------------------------------------------------------

// PIR motion sensor digital output (HIGH when motion detected).
#define PD_PIN_PIR              14

// Push button, active LOW with internal pull-up.
// Short press: cycle OLED page. Long press: clear accumulated counters.
#define PD_PIN_BUTTON           12

// RGB status LED, common cathode (active HIGH).
#define PD_PIN_LED_R            25
#define PD_PIN_LED_G            26
#define PD_PIN_LED_B            27

// I2C bus for the SSD1306 OLED panel (128x64).
#define PD_PIN_I2C_SDA          21
#define PD_PIN_I2C_SCL          22
#define PD_OLED_ADDR            0x3C
#define PD_OLED_WIDTH           128
#define PD_OLED_HEIGHT          64

// Debounce and state-machine timing, in milliseconds.
#define PD_PIR_DEBOUNCE_MS      150
#define PD_LEAVE_HOLD_MS        3000   // PIR low this long -> considered away
#define PD_BUTTON_DEBOUNCE_MS    20
#define PD_BUTTON_LONG_MS      1500
#define PD_PAGE_AUTO_MS        5000
#define PD_LOOP_INTERVAL_MS     100
#define PD_SAVE_INTERVAL_MS   30000

// Session dwell used for the on-screen level bar (seconds).
#define PD_BAR_SESSION_LIMIT_S  900

// Non-volatile storage namespace and keys.
#define PD_NVS_NAMESPACE       "presdesk"
#define PD_NVS_KEY_EVENTS      "events"
#define PD_NVS_KEY_TOTAL_SEC   "total_sec"
