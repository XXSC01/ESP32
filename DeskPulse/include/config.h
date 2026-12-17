#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------- Pin assignment ----------
#define PIN_I2C_SDA          21
#define PIN_I2C_SCL          22
#define PIN_DHT              4
#define PIN_NEOPIXEL         5
#define PIN_BUTTON           18

// ---------- NeoPixel ----------
#define NEOPIXEL_COUNT       8
#define NEOPIXEL_TYPE       NEO_GRB + NEO_KHZ800

// ---------- Sampling periods (ms) ----------
#define SENSOR_SAMPLE_MS     2000
#define DISPLAY_REFRESH_MS   500
#define LED_UPDATE_MS        200
#define BUTTON_DEBOUNCE_MS   30

// ---------- Comfort thresholds ----------
// Temperature in Celsius, humidity in %, light in lux.
#define TEMP_MIN_C           18.0f
#define TEMP_MAX_C           28.0f
#define HUM_MIN              35.0f
#define HUM_MAX              60.0f
#define LIGHT_MIN_LUX        100.0f
#define LIGHT_MAX_LUX        800.0f

// Hard temperature limit: red when exceeded.
#define TEMP_HARD_MAX_C      32.0f

// ---------- I2C ----------
#define OLED_ADDR           0x3C
#define BH1750_ADDR        0x23

// ---------- DHT model ----------
// DHT22 = AM2302; switch to DHT11 if your sensor is the DHT11.
#define DHT_TYPE            DHT22

#endif // CONFIG_H
