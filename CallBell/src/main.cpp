#include <Arduino.h>
#include "config.h"
#include "bell_queue.h"
#include "bell_settings.h"
#include "rgb_indicator.h"
#include "buzzer.h"
#include "button_input.h"
#include "oled_display.h"
#include "panel_view.h"
#include "bell_network.h"

BellQueue     g_queue;
BellSettings  g_settings;
RgbIndicator  g_rgb;
Buzzer        g_buzzer;
ButtonInput   g_button;
OledDisplay   g_oled;
PanelView     g_view;
BellNetwork   g_network;

void setup() {
    Serial.begin(CB_SERIAL_BAUD);
    delay(150);
    Serial.println("[CallBell] booting");

    g_settings.begin();
    g_queue.begin(g_settings.lastSeq());
    g_rgb.begin();
    g_buzzer.begin();
    g_button.begin(CB_PIN_BUTTON);
    g_oled.begin();
    g_view.begin(&g_oled, &g_queue, &g_settings);
    g_network.begin(&g_queue, &g_settings);
}

void loop() {
    g_button.loop();

    if (g_button.shortPress()) {
        g_view.onShortPress();
    }
    if (g_button.longPress()) {
        g_settings.setMuted(!g_settings.muted());
    }

    bool pending = g_queue.pendingCount() > 0;
    g_rgb.setState(pending ? RgbState::Pending : RgbState::Idle);
    g_buzzer.setActive(pending && !g_settings.muted());

    g_network.loop();

    uint32_t now = millis();
    static uint32_t lastRender = 0;
    if (now - lastRender >= CB_RENDER_INTERVAL_MS) {
        lastRender = now;
        g_view.render(g_settings.muted(), g_network.wifiIp());

        const BellItem* current = g_queue.current();
        Serial.printf(
            "{\"uptime_ms\":%lu,\"pending\":%d,\"capacity\":%d,\"muted\":%s,"
            "\"wifi\":%s,\"seq\":%lu,\"source\":\"%s\",\"text\":\"%s\"}\n",
            (unsigned long)now, g_queue.pendingCount(), g_queue.capacity(),
            g_settings.muted() ? "true" : "false",
            g_network.wifiReady() ? "true" : "false",
            (unsigned long)(current ? current->seq : 0),
            current ? current->source.c_str() : "",
            current ? current->text.c_str() : "");
    }

    g_rgb.loop();
    g_buzzer.loop();
}
