/*
 * DeskPulse - ESP32 desk environment status indicator.
 *
 * Reads temperature/humidity and ambient light, maps the readings to a status
 * level, drives an OLED panel and a NeoPixel strip. A button toggles between
 * automatic environment mode and manual focus mode (blue LED).
 *
 * Firmware: C++ / Arduino framework, PlatformIO.
 * Companion Python tools live in the tools/ directory.
 */

#include <Arduino.h>
#include <Wire.h>
#include "config.h"
#include "sensors.h"
#include "led_status.h"
#include "display.h"
#include "button.h"

static Sensors sensors;
static LedStatus leds;
static DisplayPanel panel;
static ButtonHandler button;

static bool focusMode = false;
static SensorData current;

static StatusLevel evaluate(const SensorData &d, bool focus) {
    if (focus) return StatusLevel::FocusMode;

    int off = 0;
    if (d.tempOk && (d.temperatureC < TEMP_MIN_C || d.temperatureC > TEMP_MAX_C)) off++;
    if (d.humOk && (d.humidity < HUM_MIN || d.humidity > HUM_MAX)) off++;
    if (d.lightOk && (d.lightLux < LIGHT_MIN_LUX || d.lightLux > LIGHT_MAX_LUX)) off++;

    bool hardTemp = d.tempOk && d.temperatureC > TEMP_HARD_MAX_C;
    if (hardTemp || off >= 2) return StatusLevel::MajorOff;
    if (off == 1) return StatusLevel::MinorOff;
    return StatusLevel::Comfort;
}

static void publishSerial(const SensorData &d, StatusLevel level, bool focus) {
    // Simple CSV line for the Python companion tool.
    Serial.print(d.tempOk ? d.temperatureC : NAN); Serial.print(',');
    Serial.print(d.humOk ? d.humidity : NAN);     Serial.print(',');
    Serial.print(d.lightOk ? d.lightLux : NAN);  Serial.print(',');
    Serial.print((int)level); Serial.print(',');
    Serial.println(focus ? 1 : 0);
}

void setup() {
    Serial.begin(115200);
    delay(100);

    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
    sensors.begin();
    leds.begin();
    panel.begin();
    button.begin();

    Serial.println(F("DeskPulse started. CSV: temp,hum,light,level,focus"));
}

void loop() {
    static unsigned long lastSample = 0;
    static unsigned long lastDisplay = 0;
    unsigned long now = millis();

    if (button.pressed()) {
        focusMode = !focusMode;
    }

    if (now - lastSample >= SENSOR_SAMPLE_MS) {
        lastSample = now;
        sensors.read(current);
        StatusLevel level = evaluate(current, focusMode);
        leds.setStatus(level, /*breathe=*/ focusMode);
        publishSerial(current, level, focusMode);
    }

    if (now - lastDisplay >= DISPLAY_REFRESH_MS) {
        lastDisplay = now;
        StatusLevel level = evaluate(current, focusMode);
        panel.render(current, level, focusMode);
    }

    leds.update();
}
