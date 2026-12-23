#pragma once

// ---------------------------------------------------------------------------
// CallBell configuration
//
// A LAN desktop call bell and message queue terminal (network-controlled
// side). A local button press or a remote HTTP/UDP request enqueues a call
// message; the OLED, RGB LED and buzzer announce it, and a button press or a
// remote request acknowledges (confirms) the head of the queue.
//
// Wi-Fi association, an HTTP control API and UDP announcement / command
// channels are provided by the Arduino-ESP32 core; no third-party firmware
// library is required.
// ---------------------------------------------------------------------------

// Wi-Fi credentials: edit before flashing.
#define CB_WIFI_SSID       "your-wifi-ssid"
#define CB_WIFI_PASSWORD   "your-wifi-password"

// Human readable device name reported in status packets.
#define CB_DEVICE_NAME     "callbell-01"

// I2C bus used by the SSD1306 OLED panel.
#define CB_PIN_I2C_SDA        21
#define CB_PIN_I2C_SCL        22
#define CB_OLED_ADDR          0x3C
#define CB_OLED_WIDTH         128
#define CB_OLED_HEIGHT        64

// RGB LED pins (common cathode, active HIGH). Set a pin to -1 if the board
// wiring uses a single built-in LED instead.
#define CB_PIN_LED_R          25
#define CB_PIN_LED_G          26
#define CB_PIN_LED_B          27

// Active buzzer and push button. The button is wired to GND and uses the
// internal pull-up (active-low). GPIO34-39 are input-only and have no
// internal pull-up, so GPIO4 is used.
#define CB_PIN_BUZZER         32
#define CB_PIN_BUTTON         4
#define CB_BUTTON_DEBOUNCE_MS 20
#define CB_LONG_PRESS_MS      700

// Network endpoints.
#define CB_HTTP_PORT             80
#define CB_UDP_ANNOUNCE_PORT      50010   // broadcast announcements go here
#define CB_UDP_COMMAND_PORT       50011   // inbound remote commands arrive here
#define CB_ANNOUNCE_INTERVAL_MS   5000
#define CB_RECONNECT_INTERVAL_MS  10000

// Message queue capacity and field lengths.
#define CB_QUEUE_SIZE         8
#define CB_SOURCE_LEN         16
#define CB_TEXT_LEN           48

// Panel refresh / serial report period (milliseconds).
#define CB_RENDER_INTERVAL_MS 200

// Serial console baud rate (USB CDC telemetry).
#define CB_SERIAL_BAUD        115200

// NVS namespace and preference keys.
#define CB_NVS_NAMESPACE      "callbell"
#define CB_NVS_MUTE_KEY       "muted"
#define CB_NVS_NAME_KEY       "devname"
#define CB_NVS_SEQ_KEY        "lastseq"

// Buzzer non-blocking beep pattern.
#define CB_BEEP_MS            120
#define CB_BEEP_GAP_MS        800
