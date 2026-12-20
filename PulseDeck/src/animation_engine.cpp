#include "animation_engine.h"
#include "config.h"
#include <math.h>

void AnimationEngine::begin(LedStrip *strip, LightSensor *light) {
    strip_ = strip;
    light_ = light;
    state_.mode = AnimMode::Breath;
    state_.frozen = false;
    state_.lastTouch = -1;
    state_.hue = 0;
    state_.brightnessLevel = 1;
    pulseOrigin_ = -1;
    pulseStartedAt_ = 0;
    chaseOffset_ = 0;
}

void AnimationEngine::setMode(AnimMode mode) {
    state_.mode = mode;
}

void AnimationEngine::toggleFreeze() {
    state_.frozen = !state_.frozen;
}

void AnimationEngine::onTouch(int8_t key) {
    if (key < 0) return;
    state_.lastTouch = key;
    state_.hue = uint16_t(key * (65536 / TOUCH_KEY_COUNT));
    pulseOrigin_ = key;
    pulseStartedAt_ = millis();
}

uint8_t AnimationEngine::safeBrightness() const {
    // Dark room or sensor fault: drop to the lowest level; bright: keep panel level.
    if (light_ && (light_->sensorFault() || light_->level() == LightLevel::Dark)) {
        return 0;
    }
    return state_.brightnessLevel;
}

void AnimationEngine::renderBreath(unsigned long now) {
    float phase = (float)(now % BREATH_PERIOD_MS) / BREATH_PERIOD_MS;
    float wave = 0.5f - 0.5f * cosf(phase * 2.0f * PI); // 0..1 sine
    uint8_t val = (uint8_t)(40 + wave * 180);
    for (uint8_t i = 0; i < strip_->count(); i++) {
        strip_->setPixelHSV(i, state_.hue, 220, val);
    }
}

void AnimationEngine::renderChase(unsigned long now) {
    chaseOffset_ = (now / ANIM_FRAME_MS) % strip_->count();
    for (uint8_t i = 0; i < strip_->count(); i++) {
        bool lit = ((i + chaseOffset_) % strip_->count()) == 0;
        strip_->setPixelHSV(i, state_.hue, 220, lit ? 220 : 30);
    }
}

void AnimationEngine::renderBlink(unsigned long now) {
    uint8_t half = strip_->count() / 2;
    bool phaseOn = (now / 400) % 2 == 0;
    for (uint8_t i = 0; i < strip_->count(); i++) {
        bool side = i < half;
        bool lit = side ? phaseOn : !phaseOn;
        strip_->setPixelHSV(i, state_.hue, 220, lit ? 180 : 25);
    }
}

void AnimationEngine::renderPulse(unsigned long now) {
    for (uint8_t i = 0; i < strip_->count(); i++) {
        strip_->setPixelHSV(i, state_.hue, 200, 25); // static base glow
    }
    if (pulseOrigin_ < 0) return;
    unsigned long elapsed = now - pulseStartedAt_;
    if (elapsed > PULSE_DECAY_MS) {
        pulseOrigin_ = -1;
        return;
    }
    float decay = 1.0f - (float)elapsed / PULSE_DECAY_MS;
    uint8_t radius = (uint8_t)(decay * strip_->count() / 2);
    for (uint8_t i = 0; i < strip_->count(); i++) {
        int dist = abs((int)i - (int)pulseOrigin_);
        dist = min(dist, (int)strip_->count() - dist); // wrap-around distance
        if (dist <= radius) {
            uint8_t val = (uint8_t)(decay * 220);
            strip_->setPixelHSV(i, state_.hue, 220, val);
        }
    }
}

void AnimationEngine::update(unsigned long now) {
    if (!strip_) return;
    state_.brightnessLevel = safeBrightness();
    strip_->setBrightnessLevel(state_.brightnessLevel);

    if (state_.frozen) {
        strip_->show();
        return;
    }

    switch (state_.mode) {
        case AnimMode::Breath: renderBreath(now); break;
        case AnimMode::Chase:  renderChase(now); break;
        case AnimMode::Blink:  renderBlink(now); break;
        case AnimMode::Pulse:  renderPulse(now); break;
    }
    strip_->show();
}
