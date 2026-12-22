#include "motion_metrics.h"
#include "config.h"
#include <math.h>

void MotionMetrics::begin() {
    baseX_ = 0.0F;
    baseY_ = 0.0F;
    baseZ_ = 1.0F;  // assume the board starts roughly level, gravity on Z
    windowIndex_ = 0;
    windowCount_ = 0;
    vibRms_ = 0.0F;
    tiltDeg_ = 0.0F;
    rollDeg_ = 0.0F;
    pitchDeg_ = 0.0F;
}

void MotionMetrics::update(float ax, float ay, float az) {
    // Slow-moving gravity baseline, subtracted to isolate vibration residual.
    const float alpha = 0.05F;
    baseX_ += (ax - baseX_) * alpha;
    baseY_ += (ay - baseY_) * alpha;
    baseZ_ += (az - baseZ_) * alpha;

    float rx = ax - baseX_;
    float ry = ay - baseY_;
    float rz = az - baseZ_;
    float mag = sqrtf(rx * rx + ry * ry + rz * rz);

    window_[windowIndex_] = mag;
    windowIndex_ = (windowIndex_ + 1) % VB_SAMPLE_WINDOW;
    if (windowCount_ < VB_SAMPLE_WINDOW) ++windowCount_;

    float sumSq = 0.0F;
    for (int i = 0; i < windowCount_; ++i) {
        sumSq += window_[i] * window_[i];
    }
    vibRms_ = sqrtf(sumSq / static_cast<float>(windowCount_));

    // Tilt angles from the gravity projection; combined tilt magnitude.
    pitchDeg_ = atan2f(ax, sqrtf(ay * ay + az * az)) * RAD_TO_DEG;
    rollDeg_  = atan2f(ay, sqrtf(ax * ax + az * az)) * RAD_TO_DEG;
    tiltDeg_  = sqrtf(pitchDeg_ * pitchDeg_ + rollDeg_ * rollDeg_);
}
