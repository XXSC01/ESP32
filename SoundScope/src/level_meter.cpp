#include "level_meter.h"
#include "config.h"

LevelMeter::LevelMeter() : _state(), _peakHoldUntil(0) {
    _state.level = 0.0f;
    _state.peak = 0.0f;
    _state.average = 0.0f;
    _state.alarm = false;
    _state.fault = false;
    _state.windows = 0;
}

float LevelMeter::rmsToLevel(float rms) const {
    const float span = RMS_CEIL_COUNTS - RMS_FLOOR_COUNTS;
    if (span <= 1.0f) return 0.0f;
    float level = (rms - RMS_FLOOR_COUNTS) / span * 100.0f;
    if (level < 0.0f) level = 0.0f;
    if (level > 100.0f) level = 100.0f;
    return level;
}

void LevelMeter::update(const MicWindow &window, uint32_t nowMs) {
    const float level = rmsToLevel(window.rms);
    _state.windows++;
    _state.fault = window.fault;
    _state.level = level;

    if (_state.windows == 1) {
        _state.average = level;
    } else {
        _state.average = LEVEL_EMA_ALPHA * level +
                         (1.0f - LEVEL_EMA_ALPHA) * _state.average;
    }

    if (level >= _state.peak) {
        _state.peak = level;
        _peakHoldUntil = nowMs + PEAK_HOLD_MS;
    } else if ((int32_t)nowMs < (int32_t)_peakHoldUntil) {
        // Peak marker held; keep the previous peak until the hold window ends.
    } else if (_state.peak > level) {
        // Slow timed decay after the hold window expires.
        _state.peak = max(level, _state.peak - 1.0f);
    }

    _state.alarm = (!window.fault) && (level >= ALARM_LEVEL_THRESHOLD);
}

void LevelMeter::resetPeak() {
    _state.peak = 0.0f;
    _peakHoldUntil = 0;
}

const LevelState &LevelMeter::state() const {
    return _state;
}
