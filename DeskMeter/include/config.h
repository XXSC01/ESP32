#pragma once

// ---------------------------------------------------------------------------
// DeskMeter configuration
//
// Reads the ESP32 internal temperature sensor and an LDR light level on an
// ADC pin, draws two level bars on a 128x64 SSD1306 OLED over I2C, and
// broadcasts a JSON telemetry packet over UDP for the Python logger.
// ---------------------------------------------------------------------------

#define DM_WIFI_SSID      "your-wifi-ssid"
#define DM_WIFI_PASSWORD  "your-wifi-password"
#define DM_DEVICE_NAME    "deskmeter-01"

// I2C bus for the OLED panel.
#define DM_PIN_I2C_SDA    21
#define DM_PIN_I2C_SCL    22
#define DM_OLED_ADDR      0x3C
#define DM_OLED_WIDTH     128
#define DM_OLED_HEIGHT    64

// Light-dependent resistor on an ADC-capable pin.
#define DM_PIN_LDR        34

// Telemetry broadcast interval (milliseconds).
#define DM_TELEMETRY_INTERVAL_MS 10000
#define DM_UDP_PORT       50010
#define DM_RECONNECT_INTERVAL_MS 10000
