#include "panel_view.h"
#include "config.h"
#include <stdio.h>

void PanelView::begin(OledDisplay& panel) {
    panel_ = &panel;
    mode_ = ViewMode::VIBRATION;
    cursor_ = 0;
}

void PanelView::onShortPress(AlarmSettings& settings) {
    if (mode_ == ViewMode::SETTINGS) {
        applyCurrent(settings);
        mode_ = ViewMode::VIBRATION;  // leave Settings after applying the row
    } else {
        if (mode_ == ViewMode::VIBRATION)      mode_ = ViewMode::TILT;
        else if (mode_ == ViewMode::TILT)      mode_ = ViewMode::SETTINGS;
        else                                    mode_ = ViewMode::VIBRATION;
    }
}

void PanelView::onLongPress(AlarmSettings& settings) {
    if (mode_ == ViewMode::SETTINGS) {
        cursor_ = static_cast<uint8_t>((cursor_ + 1) % 3);
    } else {
        settings.toggleMuted();
        settings.save();
    }
}

void PanelView::applyCurrent(AlarmSettings& settings) {
    switch (cursor_) {
        case 0: {
            float v = settings.vibThresholdG() + VB_VIB_STEP_G;
            if (v > VB_VIB_MAX_G) v = VB_VIB_MIN_G;
            settings.setVibThresholdG(v);
            break;
        }
        case 1: {
            float v = settings.tiltThresholdDeg() + VB_TILT_STEP_DEG;
            if (v > VB_TILT_MAX_DEG) v = VB_TILT_MIN_DEG;
            settings.setTiltThresholdDeg(v);
            break;
        }
        case 2:
            settings.toggleMuted();
            break;
    }
    settings.save();
}

void PanelView::drawHeader(const char* title) {
    panel_->fillRect(0, 0, VB_OLED_WIDTH, 8, true);
    panel_->drawText(4, 12, title);
}

void PanelView::drawStatusLine(bool alarm, bool fault) {
    const char* state = fault ? "ERROR" : (alarm ? "ALARM" : "OK");
    panel_->drawText(4, 56, state);
}

void PanelView::renderVibration(const MotionMetrics& m, const AlarmSettings& s,
                                bool alarm, bool fault) {
    drawHeader("VIBE RMS");

    char buf[24];
    snprintf(buf, sizeof(buf), "%.2f G", m.vibrationRms());
    panel_->drawText(4, 22, buf);

    snprintf(buf, sizeof(buf), "LIM %.2f", s.vibThresholdG());
    panel_->drawText(72, 22, buf);

    int level = static_cast<int>(m.vibrationRms() / VB_VIB_MAX_G * 118.0F);
    level = constrain(level, 0, 118);
    panel_->fillRect(4, 36, static_cast<uint8_t>(level), 8, true);

    int thrX = 4 + static_cast<int>(s.vibThresholdG() / VB_VIB_MAX_G * 118.0F);
    thrX = constrain(thrX, 4, 122);
    panel_->fillRect(static_cast<uint8_t>(thrX), 34, 1, 12, true);

    snprintf(buf, sizeof(buf), "THR %.2fG", s.vibThresholdG());
    panel_->drawText(4, 46, buf);
    drawStatusLine(alarm, fault);
}

void PanelView::renderTilt(const MotionMetrics& m, const AlarmSettings& s,
                           bool alarm, bool fault) {
    drawHeader("TILT");

    char buf[24];
    snprintf(buf, sizeof(buf), "%.1f DEG", m.tiltDeg());
    panel_->drawText(4, 20, buf);

    snprintf(buf, sizeof(buf), "R %.1f", m.rollDeg());
    panel_->drawText(4, 30, buf);
    snprintf(buf, sizeof(buf), "P %.1f", m.pitchDeg());
    panel_->drawText(72, 30, buf);

    int level = static_cast<int>(m.tiltDeg() / VB_TILT_MAX_DEG * 118.0F);
    level = constrain(level, 0, 118);
    panel_->fillRect(4, 40, static_cast<uint8_t>(level), 8, true);

    int thrX = 4 + static_cast<int>(s.tiltThresholdDeg() / VB_TILT_MAX_DEG * 118.0F);
    thrX = constrain(thrX, 4, 122);
    panel_->fillRect(static_cast<uint8_t>(thrX), 38, 1, 12, true);

    snprintf(buf, sizeof(buf), "LIM %.1F D", s.tiltThresholdDeg());
    panel_->drawText(4, 50, buf);
    drawStatusLine(alarm, fault);
}

void PanelView::renderSettings(const AlarmSettings& s) {
    drawHeader("SETUP");

    char buf[24];
    snprintf(buf, sizeof(buf), "VIB %.2fG", s.vibThresholdG());
    panel_->drawText(12, 18, buf);

    snprintf(buf, sizeof(buf), "TILT %.1fD", s.tiltThresholdDeg());
    panel_->drawText(12, 32, buf);

    panel_->drawText(12, 46, s.muted() ? "MUTE ON" : "MUTE OFF");

    // Selection marker at the left edge of the active row.
    uint8_t rowY = static_cast<uint8_t>(16 + cursor_ * 14);
    panel_->fillRect(2, rowY, 6, 10, true);
}

void PanelView::render(const MotionMetrics& motion, const AlarmSettings& settings,
                       bool alarm, bool sensorFault) {
    panel_->clear();
    switch (mode_) {
        case ViewMode::VIBRATION:
            renderVibration(motion, settings, alarm, sensorFault);
            break;
        case ViewMode::TILT:
            renderTilt(motion, settings, alarm, sensorFault);
            break;
        case ViewMode::SETTINGS:
            renderSettings(settings);
            break;
    }
    panel_->show();
}
