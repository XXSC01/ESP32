#include "storage_nvs.h"
#include "config.h"
#include <Preferences.h>

bool StorageNvs::begin() {
    Preferences prefs;
    ready_ = prefs.begin(PT_NVS_NAMESPACE, false);
    return ready_;
}

void StorageNvs::load(AngleModel& model) {
    if (!ready_) return;

    Preferences prefs;
    if (!prefs.begin(PT_NVS_NAMESPACE, true)) return;

    int yaw = prefs.getInt(PT_NVS_YAW_KEY, PT_ANGLE_CENTER);
    int pitch = prefs.getInt(PT_NVS_PITCH_KEY, PT_ANGLE_CENTER);
    prefs.end();

    model.setTarget(yaw, pitch);
    model.setCurrent(yaw, pitch);
}

void StorageNvs::save(const AngleModel& model) {
    if (!ready_) return;

    Preferences prefs;
    if (!prefs.begin(PT_NVS_NAMESPACE, false)) return;
    prefs.putInt(PT_NVS_YAW_KEY, model.targetYaw());
    prefs.putInt(PT_NVS_PITCH_KEY, model.targetPitch());
    prefs.end();
}
