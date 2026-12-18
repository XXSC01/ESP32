#include "settings_store.h"
#include "config.h"

bool SettingsStore::begin() {
    return prefs_.begin(NVS_NAMESPACE, false);
}

static String key(uint8_t index, const char *field) {
    return String(index) + "_" + field;
}

void SettingsStore::saveChannel(uint8_t index, const RelayChannel &channel) {
    const ChannelConfig &cfg = channel.config();
    prefs_.putUChar(key(index, "mode").c_str(), static_cast<uint8_t>(cfg.mode));
    prefs_.putBool(key(index, "enabled").c_str(), cfg.enabled);
    prefs_.putULong(key(index, "on_ms").c_str(), cfg.onMs);
    prefs_.putULong(key(index, "off_ms").c_str(), cfg.offMs);
    prefs_.putULong(key(index, "cycles").c_str(), cfg.cycleCount);
}

void SettingsStore::loadChannel(uint8_t index, RelayChannel &channel) {
    ChannelConfig cfg = channel.config();
    uint8_t savedMode = prefs_.getUChar(key(index, "mode").c_str(), uint8_t(ChannelMode::Off));
    if (savedMode <= static_cast<uint8_t>(ChannelMode::Single)) {
        cfg.mode = static_cast<ChannelMode>(savedMode);
    } else {
        cfg.mode = ChannelMode::Off;
    }
    cfg.enabled = prefs_.getBool(key(index, "enabled").c_str(), false);
    cfg.onMs = max<uint32_t>(prefs_.getULong(key(index, "on_ms").c_str(), 1000), MIN_DURATION_MS);
    cfg.offMs = max<uint32_t>(prefs_.getULong(key(index, "off_ms").c_str(), 1000), MIN_DURATION_MS);
    cfg.cycleCount = prefs_.getULong(key(index, "cycles").c_str(), CONTINUOUS_CYCLES);
    channel.applyConfig(cfg);
}

void SettingsStore::saveRuntime(uint8_t index, const RelayChannel &channel) {
    const ChannelRuntime &rt = channel.runtime();
    prefs_.putUChar(key(index, "state").c_str(), static_cast<uint8_t>(rt.state));
    prefs_.putBool(key(index, "output").c_str(), rt.outputOn);
    prefs_.putULong(key(index, "cycles_done").c_str(), rt.completedCycles);
    prefs_.putULong(key(index, "phase_end").c_str(), rt.phaseEndsAt);
}

void SettingsStore::loadRuntime(uint8_t index, RelayChannel &channel) {
    ChannelRuntime rt;
    uint8_t savedState = prefs_.getUChar(key(index, "state").c_str(), uint8_t(ChannelState::Idle));
    if (savedState <= static_cast<uint8_t>(ChannelState::Done)) {
        rt.state = static_cast<ChannelState>(savedState);
    } else {
        rt.state = ChannelState::Idle;
    }
    rt.outputOn = prefs_.getBool(key(index, "output").c_str(), false);
    rt.completedCycles = prefs_.getULong(key(index, "cycles_done").c_str(), 0);
    rt.phaseEndsAt = prefs_.getULong(key(index, "phase_end").c_str(), 0);
    channel.restoreRuntime(rt);
}
