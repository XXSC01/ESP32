#include <Arduino.h>
#include "config.h"
#include "motor_driver.h"
#include "sonar.h"
#include "robot_controller.h"
#include "racer_network.h"

MotorDriver    g_motors;
Sonar          g_sonar;
RobotController g_robot;
RacerNetwork   g_network;

void setup() {
    Serial.begin(115200);
    delay(200);
    Serial.println("[TinyRacer] booting");

    g_motors.begin();
    g_sonar.begin(TR_PIN_TRIG, TR_PIN_ECHO);
    g_robot.begin(&g_motors, &g_sonar);
    g_network.begin(&g_robot);
}

void loop() {
    g_robot.loop();
    g_network.loop();
    delay(20);
}
