#include "alarm_settings.h"
#include "config.h"
#include <Preferences.h>

void AlarmSettings::setVibThresholdG(float value) {
    vibThresholdG_ = constrain(value, VB_VIB_MIN_G, VB_VIB_MAX_G);
}

void AlarmSettings::setTiltThresholdDeg(float value) {
    tiltThresholdDeg_ = constrain(value, VB_TILT_MIN_DEG, VB_TILT_MAX_DEG);
}

void AlarmSettings::toggleMuted() {
    muted_ = !muted_;
}

bool AlarmSettings::begin() {
    Preferences prefs;
    prefs.begin(VB_NVS_NAMESPACE, false);

    vibThresholdG_  = prefs.getFloat(VB_NVS_VIB_KEY, VB_DEFAULT_VIB_G);
    tiltThresholdDeg_ = prefs.getFloat(VB_NVS_TILT_KEY, VB_DEFAULT_TILT_DEG);
    muted_ = prefs.getBool(VB_NVS_MUTE_KEY, false);
    prefs.end();

    setVibThresholdG(vibThresholdG_);
    setTiltThresholdDeg(tiltThresholdDeg_);
    return true;
}

void AlarmSettings::save() {
    Preferences prefs;
    prefs.begin(VB_NVS_NAMESPACE, false);
    prefs.putFloat(VB_NVS_VIB_KEY, vibThresholdG_);
    prefs.putFloat(VB_NVS_TILT_KEY, tiltThresholdDeg_);
    prefs.putBool(VB_NVS_MUTE_KEY, muted_);
    prefs.end();
}
