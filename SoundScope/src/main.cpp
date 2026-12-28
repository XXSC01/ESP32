#include <Arduino.h>
#include <Wire.h>

#include "config.h"
#include "mic_sensor.h"
#include "level_meter.h"
#include "button_input.h"
#include "led_indicator.h"
#include "oled_display.h"
#include "serial_logger.h"

namespace {

MicSensor g_mic;
LevelMeter g_meter;
ButtonInput g_button;
LedIndicator g_led;
OledDisplay g_oled;
SerialLogger g_logger;

uint8_t g_page = 0;
uint32_t g_lastOledRefresh = 0;
uint32_t g_lastTelemetry = 0;
uint32_t g_pageChangedAt = 0;

constexpr uint32_t OLED_REFRESH_MS = 120;

void renderLevelPage(const LevelState &state) {
    g_oled.clear();
    g_oled.drawText(0, 0, "SOUNDSCOPE");

    char line[24];
    snprintf(line, sizeof(line), "LEVEL %3d%%", (int)state.level);
    g_oled.drawText(0, 12, line);

    g_oled.drawBar(0, 26, OledDisplay::WIDTH, 16,
                   state.level / 100.0f, state.peak / 100.0f);

    snprintf(line, sizeof(line), "PEAK %3d%%", (int)state.peak);
    g_oled.drawText(0, 48, line);

    if (state.fault) {
        g_oled.drawText(72, 48, "FAULT");
    } else if (state.alarm) {
        g_oled.drawText(72, 48, "ALARM");
    }
    g_oled.flush();
}

void renderStatsPage(const LevelState &state) {
    g_oled.clear();
    g_oled.drawText(0, 0, "STATISTICS");

    char line[24];
    snprintf(line, sizeof(line), "PEAK %3d%%", (int)state.peak);
    g_oled.drawText(0, 14, line);

    snprintf(line, sizeof(line), "AVG  %3d%%", (int)state.average);
    g_oled.drawText(0, 26, line);

    snprintf(line, sizeof(line), "WINDOWS %lu", (unsigned long)state.windows);
    g_oled.drawText(0, 38, line);

    snprintf(line, sizeof(line), "ALARM %s", state.alarm ? "ON" : "OFF");
    g_oled.drawText(0, 50, line);

    if (state.fault) {
        g_oled.drawText(72, 50, "FAULT");
    }
    g_oled.flush();
}

void renderPage(const LevelState &state) {
    if (g_page == 0) renderLevelPage(state);
    else              renderStatsPage(state);
}

} // namespace

void setup() {
    g_logger.begin();
    g_mic.begin();
    g_button.begin();
    g_led.begin();
    g_oled.begin(Wire);

    g_lastOledRefresh = millis();
    g_lastTelemetry = millis();
    g_pageChangedAt = millis();
}

void loop() {
    const uint32_t now = millis();

    // Continuous acoustic sampling window + meter update.
    const MicWindow window = g_mic.readWindow();
    g_meter.update(window, now);
    const LevelState &state = g_meter.state();

    // Button events: short press cycles pages, long press resets the peak.
    const ButtonEvent event = g_button.update(now);
    if (event == BTN_SHORT_PRESS) {
        g_page = (uint8_t)((g_page + 1) % 2);
        g_pageChangedAt = now;
    } else if (event == BTN_LONG_PRESS) {
        g_meter.resetPeak();
    }

    g_led.setAlarm(state.alarm, state.fault, now);

    // Auto-cycle pages when enabled and the dwell time has elapsed.
    if (PAGE_AUTO_CYCLE_MS > 0 &&
        (now - g_pageChangedAt) >= PAGE_AUTO_CYCLE_MS) {
        g_page = (uint8_t)((g_page + 1) % 2);
        g_pageChangedAt = now;
    }

    if ((now - g_lastOledRefresh) >= OLED_REFRESH_MS) {
        g_lastOledRefresh = now;
        renderPage(state);
    }

    if ((now - g_lastTelemetry) >= TELEMETRY_INTERVAL_MS) {
        g_lastTelemetry = now;
        g_logger.emit(state, now);
    }
}
