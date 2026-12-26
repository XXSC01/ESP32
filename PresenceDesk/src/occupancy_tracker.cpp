#include "occupancy_tracker.h"
#include "config.h"

void OccupancyTracker::begin() {
  load();
}

void OccupancyTracker::load() {
  prefs_.begin(PD_NVS_NAMESPACE, true);
  events_      = prefs_.getUInt(PD_NVS_KEY_EVENTS, 0U);
  totalDwellSec_ = prefs_.getUInt(PD_NVS_KEY_TOTAL_SEC, 0U);
  prefs_.end();
}

void OccupancyTracker::save() {
  prefs_.begin(PD_NVS_NAMESPACE, false);
  prefs_.putUInt(PD_NVS_KEY_EVENTS, events_);
  prefs_.putUInt(PD_NVS_KEY_TOTAL_SEC, totalDwellSec_);
  prefs_.end();
}

void OccupancyTracker::closeSession(uint32_t nowMs) {
  totalDwellSec_ += dwellCurrentMs_ / 1000U;
  dwellCurrentMs_ = 0;
  occupied_ = false;
  save();
  (void)nowMs;
}

void OccupancyTracker::update(bool pirOccupied, uint32_t nowMs) {
  if (pirOccupied) {
    awaySinceMs_ = 0;
    if (!occupied_) {
      // New presence session: record entry and count the event.
      occupied_    = true;
      enterAtMs_   = nowMs;
      dwellCurrentMs_ = 0;
      ++events_;
      save();
    } else {
      dwellCurrentMs_ = nowMs - enterAtMs_;
    }
    return;
  }

  // PIR reports no motion. Keep the session open until the low level has
  // held for the leave-hold window, so brief sensor drop-outs do not end
  // the session early.
  if (occupied_) {
    if (awaySinceMs_ == 0) {
      awaySinceMs_ = nowMs;
    } else if ((nowMs - awaySinceMs_) >= PD_LEAVE_HOLD_MS) {
      closeSession(nowMs);
    }
  }
}

void OccupancyTracker::resetCounters() {
  events_         = 0;
  totalDwellSec_  = 0;
  dwellCurrentMs_ = 0;
  occupied_      = false;
  awaySinceMs_    = 0;
  save();
}
