#pragma once

#include <Arduino.h>

// Serial CSV telemetry logger. One row per loop tick:
// uptime_ms,state,dwell_s,events,total_dwell_s
class Logger {
 public:
  void begin();
  void log(uint32_t uptimeMs, bool occupied, uint32_t dwellSec,
           uint32_t events, uint32_t totalSec);
};
