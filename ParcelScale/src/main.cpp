#include <Arduino.h>

#include "config.h"
#include "hx711_sensor.h"
#include "weight_filter.h"
#include "scale_settings.h"
#include "oled_display.h"
#include "button_input.h"
#include "serial_telemetry.h"

namespace {

constexpr unsigned long UI_PERIOD_MS = 150;

Hx711Sensor g_hx(PIN_HX_DT, PIN_HX_SCK, HX_READ_TIMEOUT_US);
WeightFilter g_filter(FILTER_WINDOW, EMA_ALPHA, STABLE_SPREAD_G, STABLE_HOLD_MS);
ScaleSettings g_settings;
OledDisplay g_oled(PIN_SDA, PIN_SCL, OLED_ADDR);
ButtonInput g_button(PIN_BUTTON, BUTTON_DEBOUNCE_MS, LONG_PRESS_MS);
SerialTelemetry g_telemetry;

uint8_t g_unit = UNIT_GRAM;
bool g_sensorOk = false;
bool g_overload = false;
bool g_stable = false;
long g_lastRaw = 0;
float g_lastGrams = 0.0f;
float g_displayG = 0.0f;

char g_notice[24] = "";
unsigned long g_noticeUntilMs = 0;
unsigned long g_lastSampleMs = 0;
unsigned long g_lastUiMs = 0;
unsigned long g_lastTelemetryMs = 0;

void setNotice(const char *msg) {
    strncpy(g_notice, msg, sizeof(g_notice) - 1);
    g_notice[sizeof(g_notice) - 1] = '\0';
    g_noticeUntilMs = millis() + 1600;
}

// 读多次平均原始码，用于去皮/标定。
bool readAveragedRaw(long &avg) {
    bool ok = false;
    avg = g_hx.readAverage(5, &ok);
    return ok;
}

void doTare() {
    long avg = 0;
    if (!readAveragedRaw(avg)) {
        setNotice("SENSOR ERR");
        Serial.println(F("ACK tare fail: HX711 timeout"));
        return;
    }
    g_settings.tare(avg);
    g_filter.reset();
    setNotice("TARED");
    Serial.print(F("ACK tare offset="));
    Serial.println(avg);
}

void handleCommand(String raw) {
    raw.trim();
    raw.toUpperCase();
    if (raw.length() == 0) {
        return;
    }

    if (raw == "TARE") {
        doTare();
        return;
    }

    if (raw.startsWith("CAL")) {
        String arg = raw.substring(3);
        arg.trim();
        float knownGrams = arg.toFloat();
        if (!(knownGrams > 0.0f)) {
            setNotice("CAL BAD");
            Serial.println(F("ACK cal fail: usage CAL <grams>"));
            return;
        }

        long avg = 0;
        if (!readAveragedRaw(avg)) {
            setNotice("SENSOR ERR");
            Serial.println(F("ACK cal fail: HX711 timeout"));
            return;
        }

        if (g_settings.calibrate(avg, knownGrams, MIN_CAL_SPAN_COUNTS)) {
            g_filter.reset();
            setNotice("CAL OK");
            Serial.print(F("ACK cal ok factor="));
            Serial.println(g_settings.factor(), 4);
        } else {
            setNotice("CAL FAIL");
            Serial.println(F("ACK cal fail: span too small or bad mass"));
        }
        return;
    }

    if (raw == "UNIT G") {
        g_unit = UNIT_GRAM;
        setNotice("UNIT G");
        return;
    }
    if (raw == "UNIT KG") {
        g_unit = UNIT_KILOGRAM;
        setNotice("UNIT KG");
        return;
    }

    if (raw == "RESET") {
        g_settings.resetCalibration();
        g_filter.reset();
        setNotice("RESET");
        Serial.println(F("ACK reset calibration"));
        return;
    }

    Serial.print(F("ACK unknown command: "));
    Serial.println(raw);
}

void updateLed(unsigned long now) {
    bool on = false;
    if (!g_sensorOk) {
        on = ((now / 250) % 2) == 0;       // 故障慢闪
    } else if (g_overload) {
        on = ((now / 100) % 2) == 0;       // 过载快闪
    } else if (g_stable) {
        on = true;                         // 稳定常亮
    } else {
        on = ((now / 500) % 2) == 0;       // 测量中呼吸式慢闪
    }
    digitalWrite(PIN_LED, on ? HIGH : LOW);
}

void render() {
    g_oled.clear();
    g_oled.drawText(8, 2, "PARCEL SCALE", 1);
    g_oled.drawRect(0, 12, 128, 1, false);

    if (!g_settings.calibrated()) {
        g_oled.drawText(24, 22, "NO CAL", 2);
        String rawLine = "RAW " + String(g_lastRaw);
        g_oled.drawText(8, 44, rawLine, 1);
    } else if (!g_sensorOk) {
        g_oled.drawText(16, 26, "SENSOR ERR", 1);
    } else {
        String num;
        if (g_unit == UNIT_KILOGRAM) {
            num = String(g_displayG / G_PER_KG, 3) + " KG";
        } else {
            num = String(g_displayG, 1) + " G";
        }

        uint8_t scale = (num.length() <= 8) ? 2 : 1;
        int textW = static_cast<int>(num.length()) * 6 * scale;
        int x = (128 - textW) / 2;
        if (x < 0) x = 0;
        g_oled.drawText(x, 22, num, scale);

        float frac = g_displayG / OVERLOAD_G;
        if (frac < 0.0f) frac = 0.0f;
        if (frac > 1.0f) frac = 1.0f;
        g_oled.drawBar(8, 42, 112, 6, frac);
    }

    String status;
    if (millis() < g_noticeUntilMs) {
        status = g_notice;
    } else if (!g_sensorOk) {
        status = "HX711 FAIL";
    } else if (g_overload) {
        status = "OVERLOAD";
    } else if (!g_settings.calibrated()) {
        status = "SEND CAL <G>";
    } else if (g_stable) {
        status = "STABLE";
    } else {
        status = "MEASURING";
    }
    g_oled.drawText(8, 54, status, 1);
    g_oled.refresh();
}

}  // namespace

void setup() {
    pinMode(PIN_LED, OUTPUT);
    digitalWrite(PIN_LED, LOW);

    g_telemetry.begin(SERIAL_BAUD);
    g_settings.begin();
    g_hx.begin();
    g_button.begin();
    g_oled.begin();  // 无屏幕时内部静默降级，不影响串口功能

    g_filter.reset();
    Serial.println(F("ParcelScale boot"));
}

void loop() {
    unsigned long now = millis();

    g_button.update();
    if (g_button.consumeShortPress()) {
        doTare();
    }
    if (g_button.consumeLongPress()) {
        g_unit = (g_unit == UNIT_GRAM) ? UNIT_KILOGRAM : UNIT_GRAM;
        setNotice(g_unit == UNIT_KILOGRAM ? "UNIT KG" : "UNIT G");
    }

    String command;
    if (g_telemetry.pollCommand(command)) {
        handleCommand(command);
    }

    if (now - g_lastSampleMs >= SAMPLE_PERIOD_MS) {
        g_lastSampleMs = now;
        bool ok = false;
        long raw = g_hx.readAverage(1, &ok);
        g_sensorOk = ok;
        g_lastRaw = raw;

        if (ok) {
            float grams = 0.0f;
            if (g_settings.rawToGrams(raw, grams)) {
                g_lastGrams = grams;
                float smoothed = g_filter.update(grams);
                g_stable = g_filter.isStable();
                g_displayG = g_stable ? g_filter.stableWeight() : smoothed;
                g_overload = (grams > OVERLOAD_G);
            } else {
                g_filter.reset();
                g_stable = false;
                g_overload = false;
            }
        } else {
            g_stable = false;
            g_overload = false;
        }
    }

    if (now - g_lastUiMs >= UI_PERIOD_MS) {
        g_lastUiMs = now;
        render();
    }

    if (now - g_lastTelemetryMs >= SERIAL_PERIOD_MS) {
        g_lastTelemetryMs = now;
        g_telemetry.publish(
            now, g_lastRaw, g_lastGrams,
            g_settings.calibrated(), g_stable, g_overload, g_sensorOk,
            g_unit, g_displayG);
    }

    updateLed(now);
}
