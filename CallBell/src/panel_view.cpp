#include "panel_view.h"
#include "config.h"

void PanelView::begin(OledDisplay* oled, BellQueue* queue, BellSettings* settings) {
    oled_ = oled;
    queue_ = queue;
    settings_ = settings;
    screen_ = 0;
}

void PanelView::toggleScreen() {
    screen_ = screen_ ? 0 : 1;
}

void PanelView::onShortPress() {
    if (screen_ == 0) {
        queue_->acknowledgeCurrent();
    } else {
        screen_ = 0;
    }
}

void PanelView::render(bool muted, const String& ip) {
    muted_ = muted;
    ip_ = ip;
    oled_->clear();
    if (screen_ == 0) renderOverview();
    else              renderSettings();
    oled_->show();
}

void PanelView::renderOverview() {
    const BellItem* it = queue_->current();

    String head = "CALLBELL " + String(queue_->pendingCount()) + "/" +
                  String(queue_->capacity());
    oled_->drawText(0, 0, head);

    if (it) {
        oled_->drawText(0, 12, it->source);
        oled_->drawText(0, 24, it->text);
        oled_->drawText(0, 36, "#" + String(it->seq) + "  AGE " +
                        String(millis() - it->createdMs) + "MS");
    } else {
        oled_->drawText(0, 24, "QUEUE EMPTY");
    }

    String status = it ? (muted_ ? "MUTED" : "RINGING") : "IDLE";
    oled_->drawText(0, 50, status);
}

void PanelView::renderSettings() {
    oled_->drawText(0, 0, settings_->deviceName());
    oled_->drawText(0, 12, String("MUTE ") + (settings_->muted() ? "ON" : "OFF"));
    oled_->drawText(0, 24, "IP " + ip_);
    oled_->drawText(0, 36, "PENDING " + String(queue_->pendingCount()));
}
