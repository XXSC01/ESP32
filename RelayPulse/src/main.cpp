/*
 * RelayPulse - ESP32 LAN four-channel timed pulse relay controller.
 *
 * Each channel supports off, always-on, repeating pulse cycles, or a single
 * timed pulse. Local buttons and the web panel share the same channel state
 * machine. Configuration and runtime state are restored from NVS after reboot.
 *
 * Firmware: C++ / Arduino framework, PlatformIO.
 */

#include <Arduino.h>
#include <WiFi.h>
#include "config.h"
#include "relay_channel.h"
#include "settings_store.h"
#include "button_input.h"
#include "display_ui.h"
#include "web_server.h"

static RelayChannel channels[4];
static ChannelButton buttons[4];
static SettingsStore store;
static DisplayPanel panel;
static RelayWebServer web;

static const uint8_t relayPins[4] = {RELAY_PIN_1, RELAY_PIN_2, RELAY_PIN_3, RELAY_PIN_4};
static const int8_t buttonPins[4] = {BUTTON_PIN_1, BUTTON_PIN_2, BUTTON_PIN_3, BUTTON_PIN_4};

static String wifiIp;
static const char *wifiStatus = "no-wifi";

static void connectWifi() {
    if (strlen(WIFI_SSID) == 0) {
        Serial.println("[WiFi] WIFI_SSID is empty; AP/network setup not configured.");
        return;
    }
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    unsigned long started = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - started < WIFI_CONNECT_TIMEOUT_MS) {
        delay(200);
    }
    if (WiFi.status() == WL_CONNECTED) {
        wifiIp = WiFi.localIP().toString();
        wifiStatus = wifiIp.c_str();
        Serial.print("[WiFi] connected: ");
        Serial.println(WiFi.localIP());
    } else {
        Serial.println("[WiFi] connect failed; local buttons remain available.");
    }
}

static void saveAll() {
    for (uint8_t i = 0; i < 4; i++) {
        store.saveChannel(i, channels[i]);
        store.saveRuntime(i, channels[i]);
    }
}

void setup() {
    Serial.begin(115200);
    delay(100);

    for (uint8_t i = 0; i < 4; i++) {
        channels[i].begin(relayPins[i], i);
        buttons[i].begin(buttonPins[i]);
    }

    if (store.begin()) {
        for (uint8_t i = 0; i < 4; i++) {
            store.loadChannel(i, channels[i]);
            store.loadRuntime(i, channels[i]);
        }
        Serial.println("[NVS] settings restored.");
    } else {
        Serial.println("[NVS] open failed; using defaults.");
    }

    panel.begin();
    connectWifi();
    web.begin(channels, &store);

    Serial.println("[RelayPulse] started.");
}

void loop() {
    for (uint8_t i = 0; i < 4; i++) {
        channels[i].update();

        if (buttons[i].pressed()) {
            if (channels[i].config().mode == ChannelMode::On || channels[i].config().mode == ChannelMode::Off) {
                channels[i].setOutput(!channels[i].outputOn());
            } else {
                channels[i].triggerSingle();
            }
            saveAll();
        }
    }

    web.handle();
    panel.render(channels, wifiStatus);
    delay(10);
}
