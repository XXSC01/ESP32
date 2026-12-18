#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <Arduino.h>

enum class MotorCommand : uint8_t {
    Stop = 0,
    Forward = 1,
    Reverse = 2,
    Brake = 3,
    Coast = 4
};

class MotorChannel {
public:
    void begin(uint8_t pinA, uint8_t pinB, uint8_t pwmChannel);
    void command(MotorCommand cmd, uint16_t duty);
    uint16_t duty() const { return duty_; }
    MotorCommand currentCommand() const { return command_; }

private:
    uint8_t pinA_ = 0;
    uint8_t pinB_ = 0;
    uint8_t pwmChannel_ = 0;
    MotorCommand command_ = MotorCommand::Stop;
    uint16_t duty_ = 0;
    void writeDuty(uint16_t duty);
};

class MotorDriver {
public:
    void begin();
    void tankDrive(int16_t leftSpeed, int16_t rightSpeed); // -1000..1000
    void stop();
    const MotorChannel &left() const { return left_; }
    const MotorChannel &right() const { return right_; }

private:
    MotorChannel left_;
    MotorChannel right_;
};

#endif // MOTOR_DRIVER_H
