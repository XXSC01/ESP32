#pragma once

#include <Arduino.h>

// Debounced PIR digital input. Polled each loop; exposes the stable level
// plus one-shot rising / falling edge flags that the consumer clears by
// reading them.
class PirSensor {
 public:
  void begin();
  void poll(uint32_t nowMs);

  bool occupied() const { return stable_; }
  bool risingEdge() {
    bool e = rise_;
    rise_ = false;
    return e;
  }
  bool fallingEdge() {
    bool e = fall_;
    fall_ = false;
    return e;
  }

 private:
  bool lastRaw_  = false;
  bool stable_   = false;
  uint32_t changeAtMs_ = 0;
  bool rise_     = false;
  bool fall_     = false;
};
