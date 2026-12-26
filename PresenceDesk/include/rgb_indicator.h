#pragma once

#include <Arduino.h>

// RGB status LED (common cathode, active HIGH). Green = present, blue = away.
// flashReset() gives a brief white acknowledgement when counters are cleared.
class RgbIndicator {
 public:
  void begin();
  void setOccupied(bool occupied);
  void flashReset();

 private:
  void write(bool r, bool g, bool b);
};
