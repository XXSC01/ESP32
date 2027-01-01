#include "weight_filter.h"

WeightFilter::WeightFilter(uint8_t window, float emaAlpha, float stableSpreadG,
                           unsigned long stableHoldMs)
    : _window(window == 0 ? 1 : window),
      _alpha(emaAlpha),
      _spreadLimit(stableSpreadG),
      _holdMs(stableHoldMs),
      _samples(nullptr),
      _count(0),
      _head(0),
      _ema(0.0f),
      _hasEma(false),
      _holding(false),
      _stable(false),
      _stableWeight(0.0f),
      _stableSinceMs(0) {
    _samples = new float[_window];
    for (uint8_t i = 0; i < _window; ++i) {
        _samples[i] = 0.0f;
    }
}

WeightFilter::~WeightFilter() {
    delete[] _samples;
}

void WeightFilter::reset() {
    _count = 0;
    _head = 0;
    _hasEma = false;
    _ema = 0.0f;
    _holding = false;
    _stable = false;
    _stableWeight = 0.0f;
    _stableSinceMs = 0;
}

float WeightFilter::update(float grams) {
    // 指数滑动平均。
    if (!_hasEma) {
        _ema = grams;
        _hasEma = true;
    } else {
        _ema += _alpha * (grams - _ema);
    }

    // 环形窗口写入。
    _samples[_head] = grams;
    _head = (_head + 1) % _window;
    if (_count < _window) {
        ++_count;
    }

    float mn = _samples[0];
    float mx = _samples[0];
    float sum = 0.0f;
    for (uint8_t i = 0; i < _count; ++i) {
        float v = _samples[i];
        if (v < mn) mn = v;
        if (v > mx) mx = v;
        sum += v;
    }
    float mean = (_count > 0) ? (sum / _count) : grams;

    bool spreadOk = (_count >= _window) && ((mx - mn) <= _spreadLimit);
    unsigned long now = millis();

    if (spreadOk) {
        if (!_holding) {
            // 刚从“抖动”转入“平稳”，记录保持计时起点，之后不重复重置。
            _holding = true;
            _stableSinceMs = now;
        }
        if ((now - _stableSinceMs) >= _holdMs) {
            _stable = true;
            _stableWeight = mean;
        } else {
            _stable = false;
        }
    } else {
        _holding = false;
        _stable = false;
        _stableWeight = 0.0f;
        _stableSinceMs = now;
    }

    return _ema;
}
