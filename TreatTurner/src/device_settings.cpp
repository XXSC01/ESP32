#include "device_settings.h"

#include <Preferences.h>

#include "config.h"

namespace {
Preferences g_preferences;

float clampAngle(float angle) {
    if (angle < treatturner::MIN_ANGLE_DEG) {
        return treatturner::MIN_ANGLE_DEG;
    }
    if (angle > treatturner::MAX_ANGLE_DEG) {
        return treatturner::MAX_ANGLE_DEG;
    }
    return angle;
}
}  // namespace

void DeviceSettings::begin() {
    g_preferences.begin(treatturner::NVS_NAMESPACE, false);

    _homeAngle = g_preferences.getFloat(
        treatturner::NVS_KEY_HOME, treatturner::DEFAULT_HOME_ANGLE_DEG);
    _dispenseAngle = g_preferences.getFloat(
        treatturner::NVS_KEY_DISPENSE, treatturner::DEFAULT_DISPENSE_ANGLE_DEG);
    _dispenseCount = g_preferences.getUInt(treatturner::NVS_KEY_COUNT, 0);

    _homeAngle = clampAngle(_homeAngle);
    _dispenseAngle = clampAngle(_dispenseAngle);
}

float DeviceSettings::homeAngle() const {
    return _homeAngle;
}

float DeviceSettings::dispenseAngle() const {
    return _dispenseAngle;
}

uint32_t DeviceSettings::dispenseCount() const {
    return _dispenseCount;
}

bool DeviceSettings::setAngles(float homeAngle, float dispenseAngle,
                               String& error) {
    if (!(homeAngle >= treatturner::MIN_ANGLE_DEG &&
          homeAngle <= treatturner::MAX_ANGLE_DEG &&
          dispenseAngle >= treatturner::MIN_ANGLE_DEG &&
          dispenseAngle <= treatturner::MAX_ANGLE_DEG)) {
        error = "angle must be between 5 and 175 degrees";
        return false;
    }

    const float span = dispenseAngle - homeAngle;
    if (fabsf(span) < treatturner::MIN_ANGLE_SPAN_DEG) {
        error = "home and dispense angles must differ by at least 10 degrees";
        return false;
    }

    _homeAngle = homeAngle;
    _dispenseAngle = dispenseAngle;

    g_preferences.putFloat(treatturner::NVS_KEY_HOME, _homeAngle);
    g_preferences.putFloat(treatturner::NVS_KEY_DISPENSE, _dispenseAngle);
    return true;
}

void DeviceSettings::incrementCount() {
    ++_dispenseCount;
    g_preferences.putUInt(treatturner::NVS_KEY_COUNT, _dispenseCount);
}

void DeviceSettings::resetCount() {
    _dispenseCount = 0;
    g_preferences.putUInt(treatturner::NVS_KEY_COUNT, 0);
}
