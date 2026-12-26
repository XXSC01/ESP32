#include "button.h"
#include "config.h"

void Button::begin() {
  pinMode(PD_PIN_BUTTON, INPUT_PULLUP);
  rawPressed_    = (digitalRead(PD_PIN_BUTTON) == LOW);
  stablePressed_ = rawPressed_;
  lastChangeMs_  = 0;
  pressAtMs_      = 0;
  longFired_      = false;
}

ButtonEvent Button::poll(uint32_t nowMs) {
  bool pressed = (digitalRead(PD_PIN_BUTTON) == LOW);

  if (pressed != rawPressed_) {
    rawPressed_  = pressed;
    lastChangeMs_ = nowMs;
    return BTN_NONE;
  }

  // Wait out the debounce window before a level change becomes stable.
  if (pressed != stablePressed_) {
    if ((nowMs - lastChangeMs_) < PD_BUTTON_DEBOUNCE_MS) {
      return BTN_NONE;
    }
    stablePressed_ = pressed;
    if (pressed) {
      pressAtMs_ = nowMs;
      longFired_ = false;
    } else {
      // Stable release: a completed press ends here.
      return longFired_ ? BTN_NONE : BTN_SHORT;
    }
  }

  if (stablePressed_ && !longFired_ &&
      (nowMs - pressAtMs_) >= PD_BUTTON_LONG_MS) {
    longFired_ = true;
    return BTN_LONG;
  }

  return BTN_NONE;
}
