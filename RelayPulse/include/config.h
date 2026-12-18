#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>

// ---------- Relay output pins ----------
// IN1..IN4 on the relay module.
#define RELAY_PIN_1          13
#define RELAY_PIN_2          12
#define RELAY_PIN_3          14
#define RELAY_PIN_4          27

// Most low-level trigger modules energize the coil with LOW.
// Set to true if your module turns ON with HIGH.
#define RELAY_ACTIVE_HIGH    false

// ---------- Optional local buttons ----------
// One active-low button per channel; internal pull-up is enabled.
// Set a pin to -1 to leave a button unused.
#define BUTTON_PIN_1         0
#define BUTTON_PIN_2         4
#define BUTTON_PIN_3         5
#define BUTTON_PIN_4         18
#define BUTTON_DEBOUNCE_MS   30

// ---------- Optional SSD1306 OLED ----------
#define USE_OLED             true
#define OLED_ADDR            0x3C
#define PIN_I2C_SDA          21
#define PIN_I2C_SCL          22
#define SCREEN_WIDTH         128
#define SCREEN_HEIGHT        64

// ---------- Timing limits ----------
#define MIN_DURATION_MS      100
#define MAX_DURATION_MS      3600000UL   // 60 minutes
#define MIN_CYCLES           1
#define MAX_CYCLES           100000
#define CONTINUOUS_CYCLES    0           // cycleCount == 0 means repeat forever

// ---------- Wi-Fi ----------
// Leave SSID/password empty to use Wi-Fi provisioning defaults in this demo;
// change them before first upload, or extend with NVS provisioning.
#define WIFI_SSID            ""
#define WIFI_PASSWORD        ""
#define WIFI_CONNECT_TIMEOUT_MS 15000

// ---------- Persistence ----------
#define NVS_NAMESPACE        "relaypulse"

#endif // CONFIG_H
