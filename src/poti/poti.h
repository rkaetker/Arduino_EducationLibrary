#ifndef EDUCATION_LIBRARY_POTI_H
#define EDUCATION_LIBRARY_POTI_H

#include <Arduino.h>

extern int poti_Wert;
extern bool poti_veraendert;

// Richtet den Analogeingang des Potentiometers ein.
bool poti_anschliessen(uint8_t pin);

// Liest die Stellung direkt und gibt einen gerundeten Wert von 0 bis 100 zurueck.
int potiLesen();

#endif
