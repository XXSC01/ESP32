#pragma once

// ---------------------------------------------------------------------------
// VibeDesk configuration
//
// ADXL345 three-axis accelerometer desktop vibration + tilt local monitoring
// panel. Fully offline: no Wi-Fi, no MQTT, no network stack at all.
// Thresholds and mute state are persisted in the ESP32 NVS (Preferences).
// ---------------------------------------------------------------------------

// I2C bus shared by the ADXL345 accelerometer and the SSD1306 OLED panel.
#define VB_PIN_I2C_SDA        21
#define VB_PIN_I2C_SCL        22
#define VB_OLED_ADDR          0x3C
#define VB_ADXL_ADDR          0x53
#define VB_OLED_WIDTH         128
#define VB_OLED_HEIGHT        64

// Status LED, active buzzer and push button. The button is wired to GND and
// uses the internal pull-up (active-low).
#define VB_PIN_LED            2
#define VB_PIN_BUZZER         25
#define VB_PIN_BUTTON         27
#define VB_BUTTON_DEBOUNCE_MS 20
#define VB_LONG_PRESS_MS      700

// Default alarm thresholds. They are stored in NVS and adjustable from the
// Settings screen; the clamping bounds keep the stored values sensible.
#define VB_DEFAULT_VIB_G     0.25F   // vibration RMS acceleration, g
#define VB_DEFAULT_TILT_DEG   15.0F  // tilt away from level, degrees
#define VB_VIB_MIN_G          0.05F
#define VB_VIB_MAX_G          1.00F
#define VB_TILT_MIN_DEG       3.0F
#define VB_TILT_MAX_DEG       45.0F
#define VB_VIB_STEP_G         0.05F
#define VB_TILT_STEP_DEG      1.0F

// Motion sampling and OLED refresh timing.
#define VB_SAMPLE_INTERVAL_MS  50     // accelerometer sample period
#define VB_RENDER_INTERVAL_MS  200    // panel refresh / serial report period
#define VB_SAMPLE_WINDOW       16     // samples kept for the vibration RMS

// NVS namespace and preference keys.
#define VB_NVS_NAMESPACE      "vibedesk"
#define VB_NVS_VIB_KEY        "vib_g"
#define VB_NVS_TILT_KEY       "tilt_deg"
#define VB_NVS_MUTE_KEY       "muted"

// Serial console baud rate (the only external data path; USB CDC).
#define VB_SERIAL_BAUD        115200

// Buzzer timing.
#define VB_BEEP_MS            120
#define VB_BEEP_GAP_MS        800
