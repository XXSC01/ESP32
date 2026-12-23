#include "buzzer.h"
#include "config.h"

void Buzzer::begin() {
    pinMode(CB_PIN_BUZZER, OUTPUT);
    write(false);
}

void Buzzer::write(bool on) {
    digitalWrite(CB_PIN_BUZZER, on ? HIGH : LOW);
}

void Buzzer::setActive(bool active) {
    active_ = active;
    if (!active_) {
        beepOn_ = false;
        write(false);
    }
}

void Buzzer::loop() {
    if (!active_) return;
    uint32_t now = millis();
    if (!beepOn_) {
        if (now - lastSwitchMs_ < CB_BEEP_GAP_MS) return;
        beepOn_ = true;
        lastSwitchMs_ = now;
        write(true);
    } else {
        if (now - lastSwitchMs_ < CB_BEEP_MS) return;
        beepOn_ = false;
        lastSwitchMs_ = now;
        write(false);
    }
}
