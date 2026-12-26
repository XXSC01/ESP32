#include "rgb_indicator.h"
#include "config.h"

void RgbIndicator::begin() {
  pinMode(PD_PIN_LED_R, OUTPUT);
  pinMode(PD_PIN_LED_G, OUTPUT);
  pinMode(PD_PIN_LED_B, OUTPUT);
  write(false, false, false);
}

void RgbIndicator::write(bool r, bool g, bool b) {
  digitalWrite(PD_PIN_LED_R, r ? HIGH : LOW);
  digitalWrite(PD_PIN_LED_G, g ? HIGH : LOW);
  digitalWrite(PD_PIN_LED_B, b ? HIGH : LOW);
}

void RgbIndicator::setOccupied(bool occupied) {
  if (occupied) {
    write(false, true, false);   // green: present
  } else {
    write(false, false, true);    // blue: away
  }
}

void RgbIndicator::flashReset() {
  write(true, true, true);        // white flash
  delay(120);
  write(false, false, false);
}
