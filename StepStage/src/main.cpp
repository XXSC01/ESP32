#include <Arduino.h>
#include <Preferences.h>

#include "config.h"
#include "stepper_driver.h"
#include "stage_controller.h"
#include "button_input.h"
#include "led_indicator.h"
#include "serial_logger.h"

StepperDriver   g_driver;
StageController g_stage;
ButtonInput     g_input;
LedIndicator    g_led;
SerialLogger    g_logger;
Preferences     g_prefs;

void setup() {
    g_logger.begin();
    Serial.println("[StepStage] booting");

    g_driver.begin();
    g_stage.begin(g_driver);

    g_prefs.begin(SS_NVS_NAMESPACE, false);
    long saved = g_prefs.getLong(SS_NVS_POS_KEY, SS_POS_MIN);
    g_stage.restorePosition(saved);

    g_input.begin();
    g_led.begin();
}

void loop() {
    g_input.loop();
    ButtonEvent ev = g_input.event();

    switch (ev) {
        case ButtonEvent::Plus:
            g_stage.jog(SS_JOG_STEPS);
            break;
        case ButtonEvent::Minus:
            g_stage.jog(-SS_JOG_STEPS);
            break;
        case ButtonEvent::Home:
            g_stage.goHome();
            break;
        case ButtonEvent::None:
        default:
            break;
    }

    g_stage.update();

    LedState led = g_stage.fault()
                       ? LedState::Fault
                       : (g_stage.moving()
                              ? LedState::Moving
                              : (g_stage.homeHit() || g_stage.farHit() ? LedState::AtLimit
                                                                       : LedState::Idle));
    g_led.setState(led);
    g_led.loop();

    if (g_stage.settledAndDirty()) {
        g_prefs.putLong(SS_NVS_POS_KEY, g_stage.position());
        g_stage.clearSettledDirty();
    }

    g_logger.report(g_stage, led);
}
