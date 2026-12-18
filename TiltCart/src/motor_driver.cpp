#include "motor_driver.h"
#include "config.h"

static uint16_t clampDuty(uint16_t duty) {
    return duty > MOTOR_MAX_DUTY ? MOTOR_MAX_DUTY : duty;
}

void MotorChannel::begin(uint8_t pinA, uint8_t pinB) {
    pinA_ = pinA;
    pinB_ = pinB;
    pinMode(pinA_, OUTPUT);
    pinMode(pinB_, OUTPUT);
    ledcAttach(pinA_, MOTOR_PWM_FREQ, MOTOR_PWM_RESOLUTION);
    ledcAttach(pinB_, MOTOR_PWM_FREQ, MOTOR_PWM_RESOLUTION);
    writeDuty(0);
}

void MotorChannel::writeDuty(uint16_t duty) {
    duty_ = clampDuty(duty);
    ledcWrite(pinA_, duty_);
    ledcWrite(pinB_, duty_);
}

void MotorChannel::command(MotorCommand cmd, uint16_t duty) {
    command_ = cmd;
    duty = clampDuty(duty);

    // LEDC owns these pins after begin(); drive direction with ledcWrite only:
    // one pin receives PWM, the other stays low. Brake holds both pins high.
    switch (cmd) {
        case MotorCommand::Forward:
            ledcWrite(pinA_, duty);
            ledcWrite(pinB_, 0);
            break;
        case MotorCommand::Reverse:
            ledcWrite(pinA_, 0);
            ledcWrite(pinB_, duty);
            break;
        case MotorCommand::Brake:
            ledcWrite(pinA_, (1 << MOTOR_PWM_RESOLUTION) - 1);
            ledcWrite(pinB_, (1 << MOTOR_PWM_RESOLUTION) - 1);
            break;
        case MotorCommand::Coast:
        case MotorCommand::Stop:
        default:
            ledcWrite(pinA_, 0);
            ledcWrite(pinB_, 0);
            break;
    }
    duty_ = duty;
}

void MotorDriver::begin() {
    left_.begin(MOTOR_LEFT_A_PIN, MOTOR_LEFT_B_PIN);
    right_.begin(MOTOR_RIGHT_A_PIN, MOTOR_RIGHT_B_PIN);
}

int16_t clampSpeed(int16_t value) {
    if (value > 1000) return 1000;
    if (value < -1000) return -1000;
    return value;
}

static uint16_t speedToDuty(int16_t speed) {
    speed = clampSpeed(speed);
    uint16_t absolute = static_cast<uint16_t>(abs(speed));
    return static_cast<uint16_t>((uint32_t)absolute * MOTOR_MAX_DUTY / 1000UL);
}

void MotorDriver::tankDrive(int16_t leftSpeed, int16_t rightSpeed) {
    leftSpeed = clampSpeed(leftSpeed);
    rightSpeed = clampSpeed(rightSpeed);

    MotorCommand leftCmd = leftSpeed >= 0 ? MotorCommand::Forward : MotorCommand::Reverse;
    MotorCommand rightCmd = rightSpeed >= 0 ? MotorCommand::Forward : MotorCommand::Reverse;
    if (leftSpeed == 0) leftCmd = MotorCommand::Stop;
    if (rightSpeed == 0) rightCmd = MotorCommand::Stop;

    left_.command(leftCmd, speedToDuty(leftSpeed));
    right_.command(rightCmd, speedToDuty(rightSpeed));
}

void MotorDriver::stop() {
    left_.command(MotorCommand::Brake, MOTOR_MAX_DUTY);
    right_.command(MotorCommand::Brake, MOTOR_MAX_DUTY);
}
