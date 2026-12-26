#include "pir_sensor.h"
#include "config.h"

void PirSensor::begin() {
  pinMode(PD_PIN_PIR, INPUT);
  lastRaw_ = (digitalRead(PD_PIN_PIR) == HIGH);
  stable_  = lastRaw_;
  changeAtMs_ = 0;
  rise_ = false;
  fall_ = false;
}

void PirSensor::poll(uint32_t nowMs) {
  bool raw = (digitalRead(PD_PIN_PIR) == HIGH);

  if (raw != lastRaw_) {
    lastRaw_ = raw;
    changeAtMs_ = nowMs;
    return;
  }

  // Require the raw level to hold for the debounce window before it counts.
  if (raw != stable_ && (nowMs - changeAtMs_) >= PD_PIR_DEBOUNCE_MS) {
    if (raw) rise_ = true;
    else     fall_ = true;
    stable_ = raw;
  }
}
