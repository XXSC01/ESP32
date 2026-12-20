#include "panel_display.h"
#include "config.h"

#if USE_OLED
#include <Wire.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
#endif

void PanelDisplay::begin() {
#if USE_OLED
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        Serial.println("[Display] OLED init failed; display disabled.");
        initialized_ = false;
        return;
    }
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
    initialized_ = true;
#else
    initialized_ = false;
#endif
}

static const char *modeText(AnimMode mode) {
    switch (mode) {
        case AnimMode::Breath: return "BREATH";
        case AnimMode::Chase:  return "CHASE";
        case AnimMode::Blink:  return "BLINK";
        case AnimMode::Pulse:  return "PULSE";
        default: return "?";
    }
}

static const char *lightText(LightLevel level) {
    switch (level) {
        case LightLevel::Dark:   return "DARK";
        case LightLevel::Medium: return "MID";
        case LightLevel::Bright: return "BRIGHT";
        default: return "?";
    }
}

void PanelDisplay::render(const AnimState &anim, const LightSensor &light, int8_t touchKey) {
#if USE_OLED
    if (!initialized_) return;
    unsigned long now = millis();
    if (now - lastRenderMs_ < 500) return;
    lastRenderMs_ = now;

    oled.clearDisplay();
    oled.setCursor(0, 0);
    oled.print(F("PulseDeck "));
    oled.println(modeText(anim.mode));

    oled.setCursor(0, 14);
    oled.print(F("Touch: "));
    oled.print(touchKey < 0 ? F("--") : String(touchKey + 1));

    oled.setCursor(0, 28);
    oled.print(F("Light: "));
    oled.print(lightText(light.level()));
    oled.print(F(" ADC "));
    oled.print(light.rawValue());

    oled.setCursor(0, 42);
    oled.print(F("Bright: "));
    oled.print(anim.brightnessLevel);
    oled.print(anim.frozen ? F("  FROZEN") : F(""));

    oled.setCursor(0, 56);
    if (light.sensorFault()) oled.print(F("LDR FAULT"));
    else oled.print(F("OK"));

    oled.display();
#else
    (void)anim; (void)light; (void)touchKey;
#endif
}
