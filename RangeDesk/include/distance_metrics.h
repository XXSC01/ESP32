#pragma once

#include <Arduino.h>
#include "config.h"

// 距离统计与状态判定：中值滤波、EMA 平滑、最小/最大记录、接近报警与故障标记。
class DistanceMetrics {
public:
    DistanceMetrics();

    // 纳入一次采样。valid=false 表示本次回波无效（故障）。
    void update(bool valid, float cm);

    void resetStats();

    float current;    // 最近一次滤波后的距离（cm）
    float ema;        // 平滑后的距离（cm）
    float minCm;      // 统计窗口内最小距离
    float maxCm;      // 统计窗口内最大距离
    uint32_t samples; // 累计有效采样次数
    bool  alarm;      // 当前距离低于接近阈值
    bool  fault;      // 最近一次采样无效

private:
    float medianValue();

    float    _buf[MEDIAN_WINDOW];
    uint8_t  _head;
    uint8_t  _count;
};
