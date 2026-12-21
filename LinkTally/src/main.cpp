#include <Arduino.h>
#include "config.h"
#include "tally_state.h"
#include "status_light.h"
#include "button.h"
#include "tally_network.h"

TallyModel   g_model;
StatusLight  g_light;
TallyButton  g_button;
TallyNetwork g_network;

void setup() {
    Serial.begin(115200);
    delay(200);
    Serial.println("[LinkTally] booting");

    g_model.begin();
    g_light.begin();
    g_button.begin(LT_PIN_BUTTON);
    g_network.begin(&g_model);

    g_light.render(g_model.state);
}

void loop() {
    g_button.update();

    if (g_button.takeShortPress()) {
        g_model.presses++;
        g_model.cycle();
    }
    if (g_button.takeLongPress()) {
        g_model.presses++;
        g_model.setState("offline");
    }

    g_light.render(g_model.state);
    g_network.loop();
    delay(5);
}
