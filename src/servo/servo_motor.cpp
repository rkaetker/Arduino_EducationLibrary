#include "servo_motor.h"

#include <Servo.h>

namespace {

Servo servo_motor;
bool servo_angeschlossen = false;

} // namespace

bool servo_anschliessen(uint8_t pin)
{
    if (servo_angeschlossen) {
        return false;
    }

    servo_motor.attach(pin);
    if (!servo_motor.attached()) {
        return false;
    }

    servo_angeschlossen = true;
    servo_motor.write(SERVO_MITTE);
    return true;
}

bool drehe_motor(int winkel)
{
    if (!servo_angeschlossen || winkel < SERVO_LINKS || winkel > SERVO_RECHTS) {
        return false;
    }

    servo_motor.write(winkel);
    return true;
}

bool drehe_motor(SERVO_POSITION position)
{
    switch (position) {
        case SERVO_LINKS:
        case SERVO_MITTE:
        case SERVO_RECHTS:
            return drehe_motor(static_cast<int>(position));
        default:
            return false;
    }
}
