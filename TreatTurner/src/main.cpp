#include <Arduino.h>

#include "button_input.h"
#include "config.h"
#include "device_settings.h"
#include "serial_link.h"
#include "servo_driver.h"
#include "treat_controller.h"

namespace {

DeviceSettings g_settings;
ServoDriver g_servo(treatturner::SERVO_PIN,
                    treatturner::SERVO_SPEED_DEG_PER_SEC);
TreatController g_controller(g_servo, g_settings);
ButtonInput g_button(treatturner::BUTTON_PIN,
                     treatturner::BUTTON_DEBOUNCE_MS);
SerialLink g_serial;

uint32_t g_lastTelemetryMs = 0;

void publishStatus() {
    g_serial.publishTelemetry(
        millis(),
        feedStateName(g_controller.state()),
        g_controller.angle(),
        g_controller.dispenseCount(),
        g_settings.homeAngle(),
        g_settings.dispenseAngle(),
        g_controller.busy());
}

void handleCommand(const String& rawCommand) {
    String command = rawCommand;
    command.trim();
    command.toUpperCase();

    if (command.length() == 0) {
        return;
    }

    if (command == "PING") {
        g_serial.printLine(F("ACK ping"));
        return;
    }

    if (command == "DISPENSE" || command == "FEED") {
        if (g_controller.requestDispense(millis())) {
            g_serial.printLine(F("ACK dispense started"));
        } else {
            g_serial.printLine(F("NACK dispense busy"));
        }
        return;
    }

    if (command == "STATUS") {
        publishStatus();
        return;
    }

    if (command == "COUNT RESET") {
        g_controller.resetCount();
        g_serial.printLine(F("ACK count reset"));
        publishStatus();
        return;
    }

    float angle = 0.0f;
    if (command.startsWith("HOME") &&
        sscanf(command.c_str(), "HOME %f", &angle) == 1) {
        String error;
        if (g_controller.setAngles(angle, g_settings.dispenseAngle(), error)) {
            g_serial.printLine(F("ACK home angle set"));
            publishStatus();
        } else {
            g_serial.printLine(String(F("NACK home angle: ")) + error);
        }
        return;
    }

    if (command.startsWith("OPEN") &&
        sscanf(command.c_str(), "OPEN %f", &angle) == 1) {
        String error;
        if (g_controller.setAngles(g_settings.homeAngle(), angle, error)) {
            g_serial.printLine(F("ACK dispense angle set"));
            publishStatus();
        } else {
            g_serial.printLine(String(F("NACK dispense angle: ")) + error);
        }
        return;
    }

    float homeAngle = 0.0f;
    float dispenseAngle = 0.0f;
    if (sscanf(command.c_str(), "ANGLES %f %f",
               &homeAngle, &dispenseAngle) == 2) {
        String error;
        if (g_controller.setAngles(homeAngle, dispenseAngle, error)) {
            g_serial.printLine(F("ACK angles set"));
            publishStatus();
        } else {
            g_serial.printLine(String(F("NACK angles: ")) + error);
        }
        return;
    }

    if (command == "HELP") {
        g_serial.printLine(F("Commands: PING | DISPENSE | STATUS | "
                             "HOME <deg> | OPEN <deg> | ANGLES <home> <open> | "
                             "COUNT RESET | HELP"));
        return;
    }

    g_serial.printLine(String(F("NACK unknown command: ")) + command);
}

void updateLed(uint32_t now) {
    if (g_controller.busy()) {
        digitalWrite(treatturner::LED_PIN, HIGH);
        return;
    }

    const bool blinkOn = (now / 500) % 2 == 0;
    digitalWrite(treatturner::LED_PIN, blinkOn ? HIGH : LOW);
}

}  // namespace

void setup() {
    pinMode(treatturner::LED_PIN, OUTPUT);
    digitalWrite(treatturner::LED_PIN, LOW);

    g_serial.begin(treatturner::SERIAL_BAUD);
    g_settings.begin();
    g_servo.begin();
    g_controller.begin();
    g_button.begin();

    g_serial.printLine(F("TreatTurner ready"));
    publishStatus();
}

void loop() {
    const uint32_t now = millis();

    g_button.update();
    if (g_button.consumeShortPress()) {
        if (!g_controller.requestDispense(now)) {
            g_serial.printLine(F("NACK button dispense busy"));
        }
    }

    g_controller.update(now);

    String command;
    if (g_serial.readCommand(command)) {
        handleCommand(command);
    }

    if (now - g_lastTelemetryMs >= treatturner::TELEMETRY_PERIOD_MS) {
        g_lastTelemetryMs = now;
        publishStatus();
    }

    updateLed(now);
    delay(2);
}
