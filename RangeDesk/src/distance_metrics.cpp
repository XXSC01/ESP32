#include "distance_metrics.h"
#include "config.h"

DistanceMetrics::DistanceMetrics() {
    resetStats();
}

void DistanceMetrics::resetStats() {
    current = 0.0f;
    ema = 0.0f;
    minCm = 0.0f;
    maxCm = 0.0f;
    samples = 0;
    alarm = false;
    fault = false;
    _head = 0;
    _count = 0;
    for (uint8_t i = 0; i < MEDIAN_WINDOW; ++i) {
        _buf[i] = 0.0f;
    }
}

float DistanceMetrics::medianValue() {
    if (_count == 0) {
        return 0.0f;
    }
    float sorted[MEDIAN_WINDOW];
    for (uint8_t i = 0; i < _count; ++i) {
        sorted[i] = _buf[i];
    }
    // 小数组插入排序
    for (uint8_t i = 1; i < _count; ++i) {
        float key = sorted[i];
        int8_t j = static_cast<int8_t>(i) - 1;
        while (j >= 0 && sorted[j] > key) {
            sorted[j + 1] = sorted[j];
            --j;
        }
        sorted[j + 1] = key;
    }
    return sorted[_count / 2];
}

void DistanceMetrics::update(bool valid, float cm) {
    fault = !valid;
    if (!valid) {
        alarm = false;
        return;
    }

    // 写入中值滤波环形缓冲
    _buf[_head] = cm;
    _head = static_cast<uint8_t>((_head + 1) % MEDIAN_WINDOW);
    if (_count < MEDIAN_WINDOW) {
        ++_count;
    }

    float med = medianValue();
    current = med;
    ++samples;

    if (samples == 1) {
        ema = med;
        minCm = med;
        maxCm = med;
    } else {
        ema = EMA_ALPHA * med + (1.0f - EMA_ALPHA) * ema;
        if (med < minCm) minCm = med;
        if (med > maxCm) maxCm = med;
    }

    alarm = current < NEAR_THRESHOLD_CM;
}
