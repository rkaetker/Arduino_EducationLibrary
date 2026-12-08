#ifndef EDUCATION_LIBRARY_TOUCH_H
#define EDUCATION_LIBRARY_TOUCH_H

#include <Arduino.h>

extern bool klick;
extern bool doppel_klick;
extern bool gedrueckt_halten;

// Registriert den aktiven-HIGH-Ausgang eines TTP223 am angegebenen Pin.
bool touch_anschliessen(uint8_t pin);

#endif
