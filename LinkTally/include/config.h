#pragma once

// ---------------------------------------------------------------------------
// LinkTally configuration
//
// A LAN workstation status light: a push button cycles the local presence
// state while an RGB LED shows it. The device joins the local Wi-Fi network,
// exposes an HTTP control API and sends UDP announcements / press reports,
// so a remote tool can read the state and drive it (network-controlled side).
// ---------------------------------------------------------------------------

// Wi-Fi credentials: edit before flashing.
#define LT_WIFI_SSID      "your-wifi-ssid"
#define LT_WIFI_PASSWORD  "your-wifi-password"

// Human readable device name reported in status packets.
#define LT_DEVICE_NAME    "linktally-01"

// RGB LED pins (common cathode, active HIGH). Set a pin to -1 if the board
// wiring uses a single built-in LED instead.
#define LT_PIN_LED_R      25
#define LT_PIN_LED_G      26
#define LT_PIN_LED_B      27

// Push button pin, wired between the pin and GND; internal pull-up is used.
// GPIO34-39 are input-only and have no internal pull-up, so use GPIO4.
#define LT_PIN_BUTTON     4

// Button debounce / long press timing (milliseconds).
#define LT_DEBOUNCE_MS    30
#define LT_LONG_PRESS_MS  800

// Network endpoints.
#define LT_HTTP_PORT      80
#define LT_UDP_ANNOUNCE_PORT  50000   // broadcast announcements go here
#define LT_UDP_COMMAND_PORT   50001   // inbound remote commands arrive here
#define LT_ANNOUNCE_INTERVAL_MS 5000
#define LT_RECONNECT_INTERVAL_MS 10000
