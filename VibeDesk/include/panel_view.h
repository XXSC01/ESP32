#pragma once
#include <Arduino.h>
#include "oled_display.h"
#include "motion_metrics.h"
#include "alarm_settings.h"

// Panel screen state machine.
//   VIBRATION: RMS vibration level and threshold bar
//   TILT:      roll / pitch and combined tilt level
//   SETTINGS:  adjust vibration threshold, tilt threshold and mute switch
//
// Button events (handled together with AlarmSettings):
//   short press: next screen; on the Settings screen, adjust the selected row
//   long press:   on Settings, move the selection row; elsewhere, quick mute
//                toggle
enum class ViewMode : uint8_t { VIBRATION = 0, TILT = 1, SETTINGS = 2 };

class PanelView {
public:
    void begin(OledDisplay& panel);
    void onShortPress(AlarmSettings& settings);
    void onLongPress(AlarmSettings& settings);
    void render(const MotionMetrics& motion, const AlarmSettings& settings,
                bool alarm, bool sensorFault);

private:
    OledDisplay* panel_ = nullptr;
    ViewMode     mode_ = ViewMode::VIBRATION;
    uint8_t      cursor_ = 0;

    void drawHeader(const char* title);
    void drawStatusLine(bool alarm, bool fault);
    void renderVibration(const MotionMetrics& m, const AlarmSettings& s,
                         bool alarm, bool fault);
    void renderTilt(const MotionMetrics& m, const AlarmSettings& s,
                    bool alarm, bool fault);
    void renderSettings(const AlarmSettings& s);
    void applyCurrent(AlarmSettings& s);
};
