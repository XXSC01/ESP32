#pragma once

#include <Arduino.h>
#include "distance_metrics.h"

// 串口 JSON 遥测输出：按周期输出一行扁平 JSON，供 Python 监控脚本解析落地为 CSV。
class SerialLogger {
public:
    static void emit(const DistanceMetrics &metrics, uint32_t uptimeMs);
};
