#pragma once

#include <Arduino.h>

// 重量信号滤波与稳定判定。
// - EMA 提供平滑的显示值；
// - 定长滑窗的极差（max-min）结合持续时间，判断秤盘是否已稳定，
//   避免在重物刚放上、读数仍在抖动时把瞬时值当成最终重量。

class WeightFilter {
public:
    WeightFilter(uint8_t window, float emaAlpha, float stableSpreadG,
                 unsigned long stableHoldMs);
    ~WeightFilter();

    void reset();

    // 输入一个瞬时克重，返回当前平滑值（g）。
    float update(float grams);

    bool isStable() const { return _stable; }
    float stableWeight() const { return _stableWeight; }
    float smoothedWeight() const { return _ema; }

private:
    uint8_t _window;
    float _alpha;
    float _spreadLimit;
    unsigned long _holdMs;

    float *_samples;          // 环形窗口
    uint8_t _count;
    uint8_t _head;

    float _ema;
    bool _hasEma;
    bool _holding;        // 正在累计“持续平稳”时长
    bool _stable;
    float _stableWeight;
    unsigned long _stableSinceMs;
};
