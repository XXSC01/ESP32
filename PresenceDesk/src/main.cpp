#include <Arduino.h>
#include "config.h"
#include "pir_sensor.h"
#include "occupancy_tracker.h"
#include "button.h"
#include "rgb_indicator.h"
#include "oled_panel.h"
#include "logger.h"

PirSensor        g_pir;
OccupancyTracker g_tracker;
Button           g_button;
RgbIndicator     g_rgb;
OledPanel        g_panel;
Logger           g_logger;

uint8_t  g_page        = 0;
uint32_t g_lastPageMs  = 0;
uint32_t g_lastSaveMs  = 0;

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("[PresenceDesk] booting");

  g_pir.begin();
  g_tracker.begin();
  g_button.begin();
  g_rgb.begin();
  g_panel.begin();
  g_logger.begin();

  g_lastPageMs = millis();
  g_lastSaveMs = millis();
}

void loop() {
  uint32_t now = millis();

  g_pir.poll(now);
  g_tracker.update(g_pir.occupied(), now);

  ButtonEvent event = g_button.poll(now);
  if (event == BTN_SHORT) {
    g_page = static_cast<uint8_t>((g_page + 1U) % 2U);
    g_lastPageMs = now;
  } else if (event == BTN_LONG) {
    g_tracker.resetCounters();
    g_rgb.flashReset();
  }

  g_rgb.setOccupied(g_tracker.occupied());
  g_panel.render(g_tracker, g_page);

  if (now - g_lastPageMs >= PD_PAGE_AUTO_MS) {
    g_page ^= 1U;
    g_lastPageMs = now;
  }

  g_logger.log(now, g_tracker.occupied(), g_tracker.dwellSeconds(),
               g_tracker.eventCount(), g_tracker.totalDwellSeconds());

  if (now - g_lastSaveMs >= PD_SAVE_INTERVAL_MS) {
    g_tracker.save();
    g_lastSaveMs = now;
  }

  delay(PD_LOOP_INTERVAL_MS);
}
