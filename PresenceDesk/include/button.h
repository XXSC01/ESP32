#pragma once

#include <Arduino.h>

enum ButtonEvent {
  BTN_NONE = 0,
  BTN_SHORT,   // released before the long-press threshold
  BTN_LONG     // held at or beyond the long-press threshold (one-shot)
};

// Debounced push button on an active-low pin. Short press cycles pages;
// long press clears counters.
class Button {
 public:
  void begin();
  ButtonEvent poll(uint32_t nowMs);

 private:
  bool     rawPressed_  = false;
  bool     stablePressed_ = false;
  uint32_t lastChangeMs_ = 0;
  uint32_t pressAtMs_    = 0;
  bool     longFired_    = false;
};
