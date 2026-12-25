#include <Arduino.h>

#include "config.h"
#include "gripper_model.h"
#include "servo_link.h"
#include "button_panel.h"
#include "oled_screen.h"
#include "feedback_panel.h"
#include "telemetry.h"

namespace {

GripperModel model;
ServoLink servos;
ButtonPanel buttons;
OledScreen screen;
FeedbackPanel feedback;
Telemetry telemetry;

}  // namespace

void setup() {
    model.begin();
    telemetry.begin();
    buttons.begin();
    servos.begin();
    screen.begin();
    feedback.begin();
    telemetry.emit(model, "boot");
}

void loop() {
    buttons.poll();

    if (buttons.consume(ButtonId::Grip)) {
        model.toggleGrip();
        telemetry.emit(model, "grip");
    }
    if (buttons.consume(ButtonId::WristUp)) {
        model.wristUp();
        telemetry.emit(model, "wrist_up");
    }
    if (buttons.consume(ButtonId::WristDown)) {
        model.wristDown();
        telemetry.emit(model, "wrist_down");
    }

    // Servo tick: advance the smooth motion and refresh both servo outputs.
    static uint32_t lastServoMs = 0;
    const uint32_t now = millis();
    if (now - lastServoMs >= DC_SERVO_UPDATE_MS) {
        lastServoMs = now;
        model.update();
        servos.writeGrip(model.gripAngle());
        servos.writeWrist(model.wristAngle());
    }

    feedback.update(model);
    screen.render(model);
    telemetry.periodic(model);

    // Event flags have been consumed by feedback and telemetry above.
    model.clearEvents();
}
