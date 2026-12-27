#include <Arduino.h>

#include "config.h"
#include "gate_state.h"
#include "gate_network.h"
#include "button.h"

GateModel   g_model;
GateNetwork g_network;
GateButton  g_button;

void setup() {
    Serial.begin(NG_SERIAL_BAUD);
    delay(200);
    Serial.println("[NetGate] booting");

    pinMode(NG_PIN_STATUS_LED, OUTPUT);
    g_model.begin();
    g_button.begin(NG_PIN_BUTTON);
    g_network.begin(&g_model);
}

void loop() {
    g_button.update();

    // Short press toggles channel 0; long press switches every channel off.
    if (g_button.takeShortPress()) {
        g_model.setChannel(0, "toggle", 0);
    }
    if (g_button.takeLongPress()) {
        g_model.allOff();
    }

    g_model.update();
    g_network.loop();

    // Status LED: off while offline, slow blink once Wi-Fi is associated.
    if (!g_network.wifiReady()) {
        digitalWrite(NG_PIN_STATUS_LED, LOW);
    } else {
        digitalWrite(NG_PIN_STATUS_LED,
                     (millis() / 500) % 2 == 0 ? HIGH : LOW);
    }

    delay(NG_MAIN_LOOP_DELAY_MS);
}
