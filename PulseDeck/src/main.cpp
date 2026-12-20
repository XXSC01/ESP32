/*
 * PulseDeck - ESP32 TTP229 touch-driven WS2812B animation panel.
 *
 * Modes: breath, chase, blink, pulse ripple. Ambient LDR lowers brightness in
 * dark rooms; a long hold freezes/restores the animation. Offline, no Wi-Fi.
 */

#include <Arduino.h>
#include "config.h"
#include "touch_matrix.h"
#include "led_strip.h"
#include "light_sensor.h"
#include "animation_engine.h"
#include "panel_display.h"
#include "button_input.h"

static TouchMatrix touch;
static LedStrip strip;
static LightSensor light;
static AnimationEngine engine;
static PanelDisplay panel;
static DeckButton modeButton;
static DeckButton freezeButton;

static AnimMode nextMode(AnimMode current) {
    return static_cast<AnimMode>((static_cast<uint8_t>(current) + 1) % 4);
}

static void beep(bool on) {
    digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
}

void setup() {
    Serial.begin(115200);
    delay(100);

    pinMode(BUZZER_PIN, OUTPUT);
    beep(false);

    touch.begin();
    strip.begin();
    light.begin();
    engine.begin(&strip, &light);
    panel.begin();
    modeButton.begin(BUTTON_MODE_PIN);
    freezeButton.begin(BUTTON_FREEZE_PIN);

    Serial.println("[PulseDeck] started.");
}

void loop() {
    static unsigned long lastFrame = 0;
    unsigned long now = millis();

    touch.update();
    light.update();

    int8_t newTouch = touch.newPress();
    if (newTouch >= 0) {
        engine.onTouch(newTouch);
        beep(true);
        delay(BEEP_MS);
        beep(false);
    }

    if (modeButton.shortPress()) {
        engine.setMode(nextMode(engine.mode()));
        beep(true);
        delay(BEEP_MS);
        beep(false);
    }
    if (freezeButton.shortPress() || freezeButton.longPress()) {
        engine.toggleFreeze();
    }

    if (now - lastFrame >= ANIM_FRAME_MS) {
        lastFrame = now;
        engine.update(now);
    }

    panel.render(engine.state(), light, touch.heldKey());

    // CSV telemetry: mode, frozen, touch, light level, ADC, brightness.
    Serial.print(static_cast<uint8_t>(engine.mode()));
    Serial.print(',');
    Serial.print(engine.frozen() ? 1 : 0);
    Serial.print(',');
    Serial.print(touch.heldKey());
    Serial.print(',');
    Serial.print(static_cast<uint8_t>(light.level()));
    Serial.print(',');
    Serial.print(light.rawValue());
    Serial.print(',');
    Serial.println(engine.state().brightnessLevel);

    delay(5);
}
