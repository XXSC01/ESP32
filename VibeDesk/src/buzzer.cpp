#include "buzzer.h"
#include "config.h"

void Buzzer::begin() {
    pinMode(VB_PIN_BUZZER, OUTPUT);
    digitalWrite(VB_PIN_BUZZER, LOW);
    alarm_ = false;
    beeping_ = false;
}

void Buzzer::setAlarm(bool alarm) {
    alarm_ = alarm;
    if (!alarm_) {
        digitalWrite(VB_PIN_BUZZER, LOW);
        beeping_ = false;
    }
}

void Buzzer::loop() {
    if (!alarm_) return;

    uint32_t now = millis();
    if (beeping_) {
        if (now - beepStartMs_ >= VB_BEEP_MS) {
            digitalWrite(VB_PIN_BUZZER, LOW);
            beeping_ = false;
            nextBeepMs_ = now + VB_BEEP_GAP_MS;
        }
    } else if (now >= nextBeepMs_) {
        digitalWrite(VB_PIN_BUZZER, HIGH);
        beeping_ = true;
        beepStartMs_ = now;
    }
}
