#include <Arduino.h>
#include "config.h"
#include "indoor_sensor.h"
#include "oled_display.h"
#include "meter_network.h"

IndoorSensor g_sensor;
OledDisplay  g_panel;
MeterNetwork g_network;

float g_tempC = 0;
int   g_lightPct = 0;
bool  g_fault = true;

static int levelBar(float value, float lo, float hi) {
    int level = static_cast<int>((value - lo) / (hi - lo) * 100.0F);
    return constrain(level, 0, 100);
}

void setup() {
    Serial.begin(115200);
    delay(200);
    Serial.println("[DeskMeter] booting");

    g_sensor.begin();
    g_panel.begin();
    g_network.begin();
}

void loop() {
    g_fault = !g_sensor.read(g_tempC, g_lightPct);

    g_panel.clear();
    g_panel.fillRect(0, 0, DM_OLED_WIDTH, 8, true);

    int tempLevel = levelBar(g_tempC, 15.0F, 50.0F);
    g_panel.fillRect(4, 20, static_cast<uint8_t>(120 * tempLevel / 100), 10, true);
    g_panel.fillRect(4, 40, static_cast<uint8_t>(120 * g_lightPct / 100), 10, true);

    if (g_fault) {
        g_panel.fillRect(4, 56, 24, 6, true);
    }

    g_panel.show();
    g_network.loop(g_tempC, g_lightPct, g_fault);
    delay(1000);
}
