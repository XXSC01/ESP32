#include "display.h"
#include "config.h"
#include <Wire.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
static Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void DisplayPanel::begin() {
    if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        Serial.println("[Display] OLED init failed.");
        initialized_ = false;
        return;
    }
    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setTextColor(SSD1306_WHITE);
    initialized_ = true;
}

const char *DisplayPanel::levelText(StatusLevel level) const {
    switch (level) {
        case StatusLevel::Comfort:   return "OK";
        case StatusLevel::MinorOff:  return "WARN";
        case StatusLevel::MajorOff:  return "BAD";
        case StatusLevel::FocusMode: return "FOCUS";
    }
    return "-";
}

void DisplayPanel::render(const SensorData &data, StatusLevel level, bool focusMode) {
    if (!initialized_) return;

    oled.clearDisplay();
    oled.setTextSize(1);
    oled.setCursor(0, 0);
    oled.print(F("DeskPulse  "));
    oled.println(focusMode ? F("FOCUS") : F("AUTO"));

    oled.setCursor(0, 14);
    oled.print(F("T: "));
    oled.print(data.tempOk ? data.temperatureC : NAN);
    oled.println(F(" C"));

    oled.setCursor(0, 26);
    oled.print(F("H: "));
    oled.print(data.humOk ? data.humidity : NAN);
    oled.println(F(" %"));

    oled.setCursor(0, 38);
    oled.print(F("L: "));
    oled.print(data.lightOk ? data.lightLux : NAN);
    oled.println(F(" lx"));

    oled.setCursor(0, 52);
    oled.print(F("State: "));
    oled.println(levelText(level));

    oled.display();
}
