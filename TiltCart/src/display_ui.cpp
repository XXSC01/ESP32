#include "display_ui.h"
#include "config.h"

#if USE_OLED
#include <Wire.h>
#include <Adafruit_SSD1306.h>

static Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
#endif

void DisplayPanel::begin() {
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

static const char *modeText(CartMode mode) {
    switch (mode) {
        case CartMode::Calibration: return "CALIB";
        case CartMode::TiltManual:  return "TILT";
        case CartMode::CruiseAvoidance: return "CRUISE";
        default: return "?";
    }
}

void DisplayPanel::render(CartMode mode, const MotionCommand &motion, const ImuReading &imu,
                          const UltrasonicSensor &ultrasonic, const SafetyState &safety) {
#if USE_OLED
    if (!initialized_) return;

    uint32_t second = millis() / 1000;
    if (second == lastRenderSecond_) return;
    lastRenderSecond_ = second;

    oled.clearDisplay();
    oled.setCursor(0, 0);
    oled.print(F("TiltCart "));
    oled.println(modeText(mode));

    oled.setCursor(0, 14);
    oled.print(F("Pitch: "));
    oled.print(imu.pitch, 1);
    oled.print(F(" Roll: "));
    oled.print(imu.roll, 1);

    oled.setCursor(0, 28);
    float distance = ultrasonic.readDistanceCm();
    oled.print(F("Dist: "));
    if (distance < 0.0f) oled.print(F("---"));
    else oled.print(distance, 1);
    oled.print(F(" cm"));

    oled.setCursor(0, 42);
    oled.print(F("L: "));
    oled.print(motion.leftSpeed);
    oled.print(F(" R: "));
    oled.print(motion.rightSpeed);

    oled.setCursor(0, 56);
    if (safety.anyFault()) oled.print(F("FAULT/BRAKE"));
    else if (safety.obstacle) oled.print(F("OBSTACLE"));
    else oled.print(F("OK"));

    oled.display();
#endif
}
