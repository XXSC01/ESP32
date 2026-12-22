#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "adxl345.h"
#include "motion_metrics.h"
#include "alarm_settings.h"
#include "led_indicator.h"
#include "buzzer.h"
#include "button_input.h"
#include "oled_display.h"
#include "panel_view.h"

Adxl345        g_sensor;
MotionMetrics g_motion;
AlarmSettings  g_settings;
LedIndicator   g_led;
Buzzer         g_buzzer;
ButtonInput    g_button;
OledDisplay    g_oled;
PanelView      g_view;

void setup() {
    Serial.begin(VB_SERIAL_BAUD);
    delay(150);
    Serial.println("[VibeDesk] booting");

    Wire.begin(VB_PIN_I2C_SDA, VB_PIN_I2C_SCL);

    g_sensor.begin();
    g_motion.begin();
    g_settings.begin();
    g_led.begin();
    g_buzzer.begin();
    g_button.begin();
    g_oled.begin();
    g_view.begin(g_oled);
}

void loop() {
    g_button.loop();
    if (g_button.shortPress()) g_view.onShortPress(g_settings);
    if (g_button.longPress()) g_view.onLongPress(g_settings);

    uint32_t now = millis();
    static uint32_t lastSample = 0;
    static uint32_t lastRender = 0;

    if (now - lastSample >= VB_SAMPLE_INTERVAL_MS) {
        lastSample = now;
        float ax, ay, az;
        if (g_sensor.readSample(ax, ay, az)) {
            g_motion.update(ax, ay, az);
        }
    }

    if (now - lastRender >= VB_RENDER_INTERVAL_MS) {
        lastRender = now;
        bool sensorFault = g_sensor.fault();
        bool alarm = !sensorFault && !g_settings.muted() &&
            (g_motion.vibrationRms() >= g_settings.vibThresholdG() ||
             g_motion.tiltDeg() >= g_settings.tiltThresholdDeg());

        g_led.setAlarm(alarm);
        g_buzzer.setAlarm(alarm);
        g_view.render(g_motion, g_settings, alarm, sensorFault);

        Serial.printf(
            "{\"uptime_ms\":%lu,\"rms_g\":%.3f,\"tilt_deg\":%.2f,"
            "\"roll_deg\":%.2f,\"pitch_deg\":%.2f,\"vib_thr\":%.2f,"
            "\"tilt_thr\":%.1f,\"alarm\":%s,\"muted\":%s,\"fault\":%s}\n",
            (unsigned long)now, g_motion.vibrationRms(), g_motion.tiltDeg(),
            g_motion.rollDeg(), g_motion.pitchDeg(),
            g_settings.vibThresholdG(), g_settings.tiltThresholdDeg(),
            alarm ? "true" : "false",
            g_settings.muted() ? "true" : "false",
            sensorFault ? "true" : "false");
    }

    g_led.loop();
    g_buzzer.loop();
}
