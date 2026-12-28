#pragma once

// ---------------------------------------------------------------------------
// SoundScope — project-wide configuration (pins, ADC scale, thresholds, timing)
// ---------------------------------------------------------------------------

// I2C bus (shared by SSD1306 OLED)
#define OLED_SDA_PIN            21
#define OLED_SCL_PIN            22
#define OLED_I2C_ADDR          0x3C

// Electret microphone module analog output (ADC1_CH7, input-only safe pin)
#define MIC_ADC_PIN             35

// Push button: other side to GND, internal pull-up enabled
#define BUTTON_PIN              27

// Status LED (active HIGH on board LED GPIO2)
#define STATUS_LED_PIN          2

// ADC configuration
#define ADC_RESOLUTION_BITS     12
#define ADC_MAX_VALUE           4095
#define MIC_SAMPLES_PER_WINDOW  256

// Acoustic level scaling. RMS is measured in raw ADC counts after removing
// the DC bias. These two anchors map RMS onto a 0..100 level bar; tune them
// against a quiet room and a normal speaking level on the bench.
#define RMS_FLOOR_COUNTS        12.0f    // below this RMS -> level 0
#define RMS_CEIL_COUNTS         160.0f   // at/above this RMS -> level 100

// Peak-hold decay: the peak marker falls back to current level after the
// level drops and PEAK_HOLD_MS has elapsed.
#define PEAK_HOLD_MS            1500

// Average level EMA smoothing factor (0..1, larger = faster reaction)
#define LEVEL_EMA_ALPHA         0.25f

// Alarm threshold (level 0..100): status LED blinks above this value
#define ALARM_LEVEL_THRESHOLD   70.0f

// Telemetry: one JSON line on this interval (milliseconds)
#define TELEMETRY_INTERVAL_MS   200

// Button timing
#define BUTTON_DEBOUNCE_MS      30
#define BUTTON_LONG_PRESS_MS    800

// OLED page auto-cycle interval (0 = manual only)
#define PAGE_AUTO_CYCLE_MS      5000

// Device identifier reported in serial telemetry
#define DEVICE_ID               "soundscope-01"
