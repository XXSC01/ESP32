#pragma once

// ---------------------------------------------------------------------------
// NetGate configuration
//
// A LAN-controlled four-channel relay gate (network-control side). A local
// button, the built-in web panel or a remote HTTP / UDP request drives each
// relay channel; per-channel on/off state is restored from NVS after a reboot.
//
// Wi-Fi association, the HTTP control API and the UDP announcement / command
// channels are provided by the Arduino-ESP32 core; no third-party firmware
// library is required.
// ---------------------------------------------------------------------------

// Wi-Fi credentials: edit before flashing.
#define NG_WIFI_SSID        "your-wifi-ssid"
#define NG_WIFI_PASSWORD   "your-wifi-password"

// Human readable device name reported in status packets.
#define NG_DEVICE_NAME     "netgate-01"

// Channel count and relay electrical level. Most low-cost relay modules
// switch on with a LOW level; set NG_RELAY_ACTIVE_LOW to false for modules
// that switch on with a HIGH level.
#define NG_CHANNEL_COUNT      4
#define NG_RELAY_ACTIVE_LOW   true

// Relay driver GPIOs for channels 0..3.
#define NG_PIN_RELAY_0      26
#define NG_PIN_RELAY_1      25
#define NG_PIN_RELAY_2      33
#define NG_PIN_RELAY_3      32

// Local push button (wired to GND, internal pull-up, active LOW) and the
// onboard status LED.
#define NG_PIN_BUTTON       14
#define NG_PIN_STATUS_LED   2

// Button timing.
#define NG_BUTTON_DEBOUNCE_MS   30
#define NG_BUTTON_LONG_PRESS_MS 1500

// Network endpoints. UDP ports are distinct from LinkTally (50000/50001)
// and CallBell (50010/50011) so both can run on the same LAN.
#define NG_HTTP_PORT              80
#define NG_UDP_ANNOUNCE_PORT      50020   // broadcast announcements go here
#define NG_UDP_COMMAND_PORT       50021   // inbound remote commands arrive here
#define NG_ANNOUNCE_INTERVAL_MS   2000
#define NG_RECONNECT_INTERVAL_MS   3000
#define NG_WIFI_BOOT_TIMEOUT_MS  15000

// Non-blocking loop housekeeping.
#define NG_MAIN_LOOP_DELAY_MS     5

// Serial console baud rate (USB CDC telemetry).
#define NG_SERIAL_BAUD            115200

// NVS namespace and preference keys.
#define NG_NVS_NAMESPACE           "netgate"
