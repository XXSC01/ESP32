#pragma once

#include <Arduino.h>
#include "config.h"
#include "occupancy_tracker.h"

// Minimal SSD1306 128x64 I2C panel driver with a built-in 5x7 font. The
// panel shows two pages: current state + dwell, and accumulated history.
class OledPanel {
 public:
  bool begin();
  void clear();
  void render(const OccupancyTracker& tracker, uint8_t page);

 private:
  uint8_t buffer_[PD_OLED_WIDTH * (PD_OLED_HEIGHT / 8)];
  bool ready_ = false;

  void command(uint8_t c);
  void show();
  void setPixel(uint8_t x, uint8_t y, bool on);
  void fillRect(uint8_t x, uint8_t y, uint8_t w, uint8_t h, bool on);
  void drawText(uint8_t x, uint8_t y, const char* text);
  static const uint8_t* glyph(char c);
};
