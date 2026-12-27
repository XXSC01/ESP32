#include <Arduino.h>
#include "config.h"
#include "angle_model.h"
#include "servo_platform.h"
#include "input_control.h"
#include "status_led.h"
#include "storage_nvs.h"
#include "serial_telemetry.h"

AngleModel       g_model;
ServoPlatform    g_servo;
InputControl     g_input;
StatusLed        g_led;
StorageNvs       g_storage;
SerialTelemetry  g_telemetry;

static bool atLimit(const AngleModel& model) {
    return model.targetYaw() == PT_ANGLE_MIN || model.targetYaw() == PT_ANGLE_MAX ||
           model.targetPitch() == PT_ANGLE_MIN || model.targetPitch() == PT_ANGLE_MAX;
}

void setup() {
    g_telemetry.begin();
    Serial.println("[PanTilt] booting");

    g_model.begin();
    g_storage.begin();
    g_storage.load(g_model);

    bool servoReady = g_servo.begin();
    g_input.begin();
    g_led.begin();

    if (!servoReady) {
        Serial.println("[PanTilt] servo PWM attach failed");
    }
}

void loop() {
    g_input.loop();
    ButtonEvent event = g_input.event();

    switch (event) {
        case ButtonEvent::YawLeft:
            g_model.moveYaw(-1);
            break;
        case ButtonEvent::YawRight:
            g_model.moveYaw(1);
            break;
        case ButtonEvent::PitchUp:
            g_model.movePitch(1);
            break;
        case ButtonEvent::PitchDown:
            g_model.movePitch(-1);
            break;
        case ButtonEvent::ResetCenter:
            g_model.resetCenter();
            break;
        case ButtonEvent::None:
        default:
            break;
    }

    g_model.updateCurrent();
    g_servo.update(g_model);

    bool moving = !g_model.motionComplete();
    LedState ledState = moving ? LedState::Moving :
                        (atLimit(g_model) ? LedState::AtLimit : LedState::Idle);
    g_led.setState(ledState);

    if (g_model.targetChanged()) {
        g_storage.save(g_model);
        g_model.clearTargetChanged();
    }

    g_led.loop();
    g_telemetry.report(g_model, ledState);
}
