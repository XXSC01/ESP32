#pragma once

#include <Arduino.h>
#include <Preferences.h>

// Presence state machine: tracks the current occupied / away state, the
// dwell time of the current session, the number of presence events and the
// accumulated dwell across all sessions. Counters persist in NVS.
class OccupancyTracker {
 public:
  void begin();
  void update(bool pirOccupied, uint32_t nowMs);

  bool occupied() const { return occupied_; }
  uint32_t dwellSeconds() const { return dwellCurrentMs_ / 1000U; }
  uint32_t eventCount() const { return events_; }
  uint32_t totalDwellSeconds() const { return totalDwellSec_; }

  void resetCounters();
  void save();

 private:
  Preferences prefs_;
  bool     occupied_       = false;
  uint32_t enterAtMs_     = 0;
  uint32_t dwellCurrentMs_ = 0;
  uint32_t awaySinceMs_   = 0;
  uint32_t events_         = 0;
  uint32_t totalDwellSec_ = 0;

  void load();
  void closeSession(uint32_t nowMs);
};
