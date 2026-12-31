#include <Arduino.h>

#include "config.h"
#include "ntc_sensor.h"
#include "tachometer.h"
#include "fan_controller.h"
#include "button_input.h"
#include "led_indicator.h"
#include "fan_network.h"
#include "serial_telemetry.h"

NtcSensor        g_sensor;
Tachometer       g_tach;
FanController    g_fan;
ButtonInput      g_button;
LedIndicator     g_led;
FanNetwork        g_network(g_fan, g_sensor, g_tach);
SerialTelemetry  g_telemetry;

void setup() {
    g_telemetry.begin();
    Serial.println("[FanPilot] booting");

    g_sensor.begin();
    g_tach.begin();
    g_fan.begin();
    g_button.begin();
    g_led.begin();
    g_network.begin();
}

void loop() {
    const uint32_t now = millis();

    g_sensor.update();
    g_tach.update();
    g_button.update();

    switch (g_button.consume()) {
        case ButtonEvent::ShortPress: {
            // Cycle off -> manual -> auto -> off.
            const FanMode current = g_fan.mode();
            if (current == FanMode::Off) {
                g_fan.setMode(FanMode::Manual);
            } else if (current == FanMode::Manual) {
                g_fan.setMode(FanMode::Auto);
            } else {
                g_fan.setMode(FanMode::Off);
            }
            break;
        }
        case ButtonEvent::LongPress: {
            // Toggle between auto thermal regulation and off.
            if (g_fan.mode() == FanMode::Auto) {
                g_fan.setMode(FanMode::Off);
            } else {
                g_fan.setMode(FanMode::Auto);
            }
            break;
        }
        case ButtonEvent::None:
        default:
            break;
    }

    g_fan.update(g_sensor.temperatureC(), g_sensor.valid(), now);
    g_network.update(now);

    LedPattern ledPattern = LedPattern::Off;
    if (!g_network.wifiConnected()) {
        ledPattern = LedPattern::FastBlink;
    } else if (g_fan.sensorFault()) {
        ledPattern = LedPattern::On;
    } else if (g_fan.cooling()) {
        ledPattern = LedPattern::SlowBlink;
    }
    g_led.setPattern(ledPattern);
    g_led.update();

    g_telemetry.update(now, g_fan, g_sensor, g_tach, g_network);

    // Small yield keeps the Wi-Fi/network stacks responsive; all application
    // timing is based on millis() and does not depend on this delay.
    delay(2);
}
