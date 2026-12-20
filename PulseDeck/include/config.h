#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------- TTP229 16-key touch matrix (2-wire serial) ----------
#define TOUCH_SDO_PIN        18   // module data out -> ESP32 input
#define TOUCH_SCL_PIN        19   // module clock    <- ESP32 output
#define TOUCH_KEY_COUNT      16
#define TOUCH_DEBOUNCE_MS    30
// TTP229 modules are commonly active-low on SDO; set true if your pad straps
// are configured active-high.
#define TOUCH_ACTIVE_LOW     true

// ---------- WS2812B strip ----------
#define LED_DATA_PIN         23
#define LED_COUNT            16
#define LED_MAX_BRIGHTNESS   120  // global ceiling, 0..255
#define LED_MIN_BRIGHTNESS   12

// ---------- Ambient light (LDR on ADC) ----------
#define LDR_ADC_PIN          34   // ADC1_CH6, input-only
#define LDR_SAMPLE_COUNT     8
#define LDR_LOW_THRESHOLD    1200 // ADC below -> dark
#define LDR_HIGH_THRESHOLD   2600 // ADC above -> bright

// ---------- Buttons (active-low, internal pull-up) ----------
#define BUTTON_MODE_PIN      4
#define BUTTON_FREEZE_PIN    5
#define BUTTON_DEBOUNCE_MS   30
#define LONG_PRESS_MS        700

// ---------- OLED ----------
#define USE_OLED             true
#define OLED_ADDR            0x3C
#define I2C_SDA_PIN          21
#define I2C_SCL_PIN          22
#define SCREEN_WIDTH         128
#define SCREEN_HEIGHT        64

// ---------- Buzzer ----------
#define BUZZER_PIN           13
#define BEEP_MS              40

// ---------- Animation timing ----------
#define ANIM_FRAME_MS        33
#define PULSE_DECAY_MS       900
#define BREATH_PERIOD_MS     2600

#endif // CONFIG_H
