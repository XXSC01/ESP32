#include "logger.h"

void Logger::begin() {
  Serial.println("uptime_ms,state,dwell_s,events,total_dwell_s");
}

void Logger::log(uint32_t uptimeMs, bool occupied, uint32_t dwellSec,
                 uint32_t events, uint32_t totalSec) {
  Serial.print(uptimeMs);
  Serial.print(',');
  Serial.print(occupied ? "PRESENT" : "AWAY");
  Serial.print(',');
  Serial.print(dwellSec);
  Serial.print(',');
  Serial.print(events);
  Serial.print(',');
  Serial.println(totalSec);
}
