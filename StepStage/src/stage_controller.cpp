#include "stage_controller.h"
#include "config.h"

void StageController::begin(StepperDriver& driver) {
    _driver = &driver;
    _position = SS_POS_MIN;
    _target = SS_POS_MIN;
    _moving = false;
    _direction = StageDirection::Stopped;
    _homing = false;
    readSwitches();
}

void StageController::restorePosition(long saved) {
    if (saved < SS_POS_MIN) saved = SS_POS_MIN;
    if (saved > SS_POS_MAX) saved = SS_POS_MAX;
    _position = saved;
    _target = saved;
    _settledDirty = false;
}

void StageController::clampTarget() {
    if (_target < SS_POS_MIN) _target = SS_POS_MIN;
    if (_target > SS_POS_MAX) _target = SS_POS_MAX;
}

void StageController::jog(int steps) {
    _homing = false;
    _target += steps;
    clampTarget();
    _settledDirty = false;
}

void StageController::goHome() {
    // If the home switch is already engaged, zero the counter at once.
    if (_homeHit) {
        _position = SS_POS_MIN;
        _target = SS_POS_MIN;
        _homing = false;
        stopMotion();
        _settledDirty = true;
        return;
    }
    _homing = true;
    _target = SS_POS_MIN;
}

void StageController::readSwitches() {
    unsigned long now = millis();
    bool homeRaw = digitalRead(SS_PIN_HOME_SWITCH) == LOW;
    bool farRaw = digitalRead(SS_PIN_FAR_SWITCH) == LOW;

    if (homeRaw != _homeRaw) {
        _homeRaw = homeRaw;
        _homeChangeMs = now;
    }
    if (farRaw != _farRaw) {
        _farRaw = farRaw;
        _farChangeMs = now;
    }

    if (homeRaw != _homeHit && now - _homeChangeMs >= SS_SWITCH_DEBOUNCE_MS) {
        _homeHit = homeRaw;
    }
    if (farRaw != _farHit && now - _farChangeMs >= SS_SWITCH_DEBOUNCE_MS) {
        _farHit = farRaw;
    }

    _fault = _homeHit && _farHit;
}

void StageController::stopMotion() {
    _moving = false;
    _direction = StageDirection::Stopped;
}

void StageController::update() {
    readSwitches();

    if (_fault) {
        stopMotion();
        return;
    }

    if (_position == _target) {
        if (_moving) {
            stopMotion();
            _settledDirty = true;
        }
        return;
    }

    StageDirection dir = (_target > _position)
                             ? StageDirection::Forward
                             : StageDirection::Backward;

    // Mechanical limit protection: do not drive into an engaged switch.
    if (dir == StageDirection::Forward && _farHit) {
        _target = _position;
        stopMotion();
        _settledDirty = true;
        return;
    }
    if (dir == StageDirection::Backward && _homeHit) {
        _target = _position;
        stopMotion();
        _settledDirty = true;
        return;
    }

    unsigned long now = millis();
    if (now - _lastStepMs < SS_STEP_INTERVAL_MS) {
        _moving = true;
        _direction = dir;
        return;
    }
    _lastStepMs = now;

    if (dir == StageDirection::Forward) {
        _driver->stepForward();
        ++_position;
    } else {
        _driver->stepBackward();
        --_position;
    }
    ++_stepsMoved;
    _moving = true;
    _direction = dir;

    // Homing completion: the carriage reached the home switch; zero counter.
    if (_homing && _homeHit) {
        _position = SS_POS_MIN;
        _target = SS_POS_MIN;
        _homing = false;
        stopMotion();
        _settledDirty = true;
    }
}
