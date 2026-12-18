#include "display_ui.h"
#include "config.h"

#if USE_OLED
#include <Wire.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
#endif

void DisplayPanel::begin() {
#if USE_OLED
    Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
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

static const char *stateText(ChannelState state) {
    switch (state) {
        case ChannelState::On:     return "ON ";
        case ChannelState::Off:    return "OFF";
        case ChannelState::Done:   return "DONE";
        default:                   return "IDLE";
    }
}

void DisplayPanel::render(const RelayChannel channels[4], const char *wifiStatus) {
#if USE_OLED
    if (!initialized_) return;

    uint32_t second = millis() / 1000;
    if (second == lastRenderSecond_) return;
    lastRenderSecond_ = second;

    oled.clearDisplay();
    oled.setCursor(0, 0);
    oled.print(F("RelayPulse "));
    oled.println(wifiStatus);

    for (uint8_t i = 0; i < 4; i++) {
        const RelayChannel &ch = channels[i];
        oled.setCursor(0, 16 + i * 12);
        oled.print(F("CH"));
        oled.print(i + 1);
        oled.print(F(" "));
        oled.print(stateText(ch.state()));
        oled.print(F(" cyc "));
        oled.print(ch.completedCycles());
        if (ch.outputOn()) {
            oled.print(F(" "));
            oled.print(ch.remainingMs() / 1000);
            oled.print(F("s"));
        }
    }
    oled.display();
#endif
}
