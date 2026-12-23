#include "bell_settings.h"
#include "config.h"
#include <Preferences.h>

void BellSettings::begin() {
    Preferences prefs;
    prefs.begin(CB_NVS_NAMESPACE, true);

    muted_ = prefs.getBool(CB_NVS_MUTE_KEY, false);
    name_ = prefs.getString(CB_NVS_NAME_KEY, CB_DEVICE_NAME);
    lastSeq_ = prefs.getUInt(CB_NVS_SEQ_KEY, 0);

    prefs.end();
}

bool BellSettings::muted() const { return muted_; }

void BellSettings::setMuted(bool muted) {
    if (muted_ == muted) return;
    muted_ = muted;
    Preferences prefs;
    prefs.begin(CB_NVS_NAMESPACE, false);
    prefs.putBool(CB_NVS_MUTE_KEY, muted_);
    prefs.end();
}

const String& BellSettings::deviceName() const { return name_; }

uint32_t BellSettings::lastSeq() const { return lastSeq_; }

void BellSettings::saveSeq(uint32_t seq) {
    if (seq <= lastSeq_) return;
    lastSeq_ = seq;
    Preferences prefs;
    prefs.begin(CB_NVS_NAMESPACE, false);
    prefs.putUInt(CB_NVS_SEQ_KEY, lastSeq_);
    prefs.end();
}
