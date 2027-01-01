#include "scale_settings.h"
#include <Preferences.h>

namespace {
constexpr const char *kNamespace = "parcelscl";
constexpr const char *kKeyOffset = "offset";
constexpr const char *kKeyFactor = "factor";
constexpr const char *kKeyCal = "cal";
}  // namespace

void ScaleSettings::begin() {
    load();
}

void ScaleSettings::load() {
    Preferences prefs;
    if (prefs.begin(kNamespace, true)) {  // 只读打开
        _offset = prefs.getLong(kKeyOffset, 0);
        _factor = prefs.getFloat(kKeyFactor, 0.0f);
        _calibrated = prefs.getBool(kKeyCal, false);
        prefs.end();
    } else {
        _offset = 0;
        _factor = 0.0f;
        _calibrated = false;
    }

    // 一致性保护：没有有效系数就不能算已校准。
    if (_factor <= 0.0f) {
        _calibrated = false;
    }
}

void ScaleSettings::save() const {
    Preferences prefs;
    if (prefs.begin(kNamespace, false)) {
        prefs.putLong(kKeyOffset, _offset);
        prefs.putFloat(kKeyFactor, _factor);
        prefs.putBool(kKeyCal, _calibrated);
        prefs.end();
    }
}

void ScaleSettings::tare(long averagedRaw) {
    _offset = averagedRaw;
    save();
}

bool ScaleSettings::calibrate(long averagedRaw, float knownGrams,
                              long minSpanCounts) {
    if (!(knownGrams > 0.0f)) {
        return false;
    }

    long span = averagedRaw - _offset;
    if (span < 0) {
        span = -span;
    }
    if (span < minSpanCounts) {
        return false;  // 载荷太轻或未去皮，无法可靠求系数
    }

    // counts/g；HX711 通道 A 增益 128 时通常为正相关，取绝对值更稳健。
    float f = static_cast<float>(averagedRaw - _offset) / knownGrams;
    if (f == 0.0f) {
        return false;
    }
    if (f < 0.0f) {
        f = -f;  // 统一为正系数，方向由原始码符号约定决定
    }

    _factor = f;
    _calibrated = true;
    save();
    return true;
}

void ScaleSettings::resetCalibration() {
    _offset = 0;
    _factor = 0.0f;
    _calibrated = false;
    save();
}

bool ScaleSettings::rawToGrams(long raw, float &grams) const {
    if (!_calibrated || _factor <= 0.0f) {
        return false;
    }
    grams = static_cast<float>(raw - _offset) / _factor;
    return true;
}
