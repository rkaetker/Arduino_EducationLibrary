#ifndef EDUCATION_LIBRARY_SERVO_MOTOR_H
#define EDUCATION_LIBRARY_SERVO_MOTOR_H

#include <Arduino.h>

enum SERVO_POSITION {
    LINKS = 0,
    MITTE = 90,
    RECHTS = 180
};

// Verbindet einen einzelnen 180-Grad-Servo und stellt ihn auf die Mitte.
bool servo_anschliessen(uint8_t pin);

// Stellt einen Winkel von 0 bis 180 Grad ein; false bei ungueltigem Winkel.
bool drehe_servo_motor(int winkel);

// Komfortauswahl fuer die drei Grundpositionen.
bool drehe_servo_motor(SERVO_POSITION position);

#endif
