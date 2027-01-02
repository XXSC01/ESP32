#include "treat_controller.h"

#include "config.h"

const char* feedStateName(FeedState state) {
    switch (state) {
        case FeedState::Opening:
            return "opening";
        case FeedState::Holding:
            return "holding";
        case FeedState::Closing:
            return "closing";
        case FeedState::Idle:
        default:
            return "idle";
    }
}

TreatController::TreatController(ServoDriver& servo,
                                 DeviceSettings& settings)
    : _servo(servo),
      _settings(settings),
      _state(FeedState::Idle),
      _stateStartedMs(0) {}

void TreatController::begin() {
    _servo.setAngle(_settings.homeAngle());
    _state = FeedState::Idle;
    _stateStartedMs = millis();
}

void TreatController::update(uint32_t now) {
    switch (_state) {
        case FeedState::Opening:
            if (!_servo.moving() ||
                now - _stateStartedMs >= treatturner::MOVE_TIMEOUT_MS) {
                enterState(FeedState::Holding, now);
            }
            break;

        case FeedState::Holding:
            if (now - _stateStartedMs >= treatturner::OPEN_HOLD_MS) {
                _servo.moveTo(_settings.homeAngle(), now);
                enterState(FeedState::Closing, now);
            }
            break;

        case FeedState::Closing:
            if (!_servo.moving() ||
                now - _stateStartedMs >= treatturner::MOVE_TIMEOUT_MS) {
                enterState(FeedState::Idle, now);
            }
            break;

        case FeedState::Idle:
        default:
            break;
    }
}

bool TreatController::requestDispense(uint32_t now) {
    if (_state != FeedState::Idle) {
        return false;
    }

    _settings.incrementCount();
    _servo.moveTo(_settings.dispenseAngle(), now);
    enterState(FeedState::Opening, now);
    return true;
}

bool TreatController::busy() const {
    return _state != FeedState::Idle;
}

FeedState TreatController::state() const {
    return _state;
}

float TreatController::angle() const {
    return _servo.currentAngle();
}

uint32_t TreatController::dispenseCount() const {
    return _settings.dispenseCount();
}

bool TreatController::setAngles(float homeAngle, float dispenseAngle,
                                 String& error) {
    if (busy()) {
        error = "cannot change angles while dispensing";
        return false;
    }

    if (!_settings.setAngles(homeAngle, dispenseAngle, error)) {
        return false;
    }

    _servo.setAngle(_settings.homeAngle());
    return true;
}

void TreatController::resetCount() {
    _settings.resetCount();
}

void TreatController::enterState(FeedState next, uint32_t now) {
    _state = next;
    _stateStartedMs = now;
}
