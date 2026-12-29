#include <Arduino.h>
#include "config.h"
#include "ultrasonic_sensor.h"
#include "distance_metrics.h"
#include "button_input.h"
#include "led_indicator.h"
#include "oled_display.h"
#include "serial_logger.h"

UltrasonicSensor sensor(PIN_TRIG, PIN_ECHO);
DistanceMetrics  metrics;
ButtonInput      button(PIN_BUTTON);
LedIndicator     led(PIN_LED);
OledDisplay      oled;

uint32_t lastSampleMs  = 0;
uint32_t lastUiMs       = 0;
uint32_t lastSerialMs  = 0;
uint8_t  activePage    = 0;

void setup() {
    Serial.begin(115200);
    sensor.begin();
    button.begin();
    led.begin();
    oled.begin();
}

void loop() {
    uint32_t now = millis();

    // 按键事件：短按翻页，长按清零统计
    button.update();
    if (button.shortPressed()) {
        activePage = activePage == 0 ? 1 : 0;
    }
    if (button.longPressed()) {
        metrics.resetStats();
    }
    button.clearEvents();

    // 周期测距采样
    if (now - lastSampleMs >= SAMPLE_PERIOD_MS) {
        lastSampleMs = now;
        float cm = 0.0f;
        bool ok = sensor.readDistance(cm);
        metrics.update(ok, ok ? cm : 0.0f);
    }

    // 状态 LED（非阻塞）
    led.setAlarm(metrics.alarm);
    led.setFault(metrics.fault);
    led.update();

    // 周期刷新 OLED
    if (now - lastUiMs >= UI_PERIOD_MS) {
        lastUiMs = now;
        if (activePage == 0) {
            oled.renderPage1(metrics);
        } else {
            oled.renderPage2(metrics);
        }
    }

    // 周期输出串口 JSON 遥测
    if (now - lastSerialMs >= SERIAL_PERIOD_MS) {
        lastSerialMs = now;
        SerialLogger::emit(metrics, now);
    }
}
