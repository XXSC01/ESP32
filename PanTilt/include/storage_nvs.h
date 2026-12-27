#pragma once
#include <Arduino.h>
#include "angle_model.h"

// Persists the last target yaw/pitch angles. Missing or invalid NVS data
// falls back to the center position instead of blocking startup.
class StorageNvs {
public:
    bool begin();
    void load(AngleModel& model);
    void save(const AngleModel& model);

private:
    bool ready_ = false;
};
