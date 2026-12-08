#ifndef LED_MATRIX_H
#define LED_MATRIX_H

#include "ArduinoGraphics.h"
#include "Arduino_LED_Matrix.h"

enum SYMBOLS {
    SMILEY,
    HERZ,
    HAUS,
    GLUEHBIRNE,
    STERN,
    WLAN,
    SCHLOSS,
    ROBOTER,
    PACMAN,
    ALIEN,
    AMOUNT
};

extern ArduinoLEDMatrix matrix;

// Initialisiert die Matrix.
void led_matrix_start();

// Zeigt ein eingebautes Symbol, ein eigenes 8x12-Bild oder einen Lauftext.
void zeige(SYMBOLS symbol);
void zeige(byte bild[8][12]);
void zeige(const char* text, int speed);

// Loescht die Anzeige.
void loeschen();

#endif
