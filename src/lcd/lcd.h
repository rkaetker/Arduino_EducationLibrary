#ifndef LCD_H
#define LCD_H

#include <LiquidCrystal_I2C.h>

extern LiquidCrystal_I2C lcd;

// Initialisiert das 16x2-I2C-LCD und schaltet die Beleuchtung ein.
void lcd_start();

// Ersetzt den Inhalt der jeweiligen LCD-Zeile durch text.
void erste_reihe_zeige(const char* text);
void zweite_reihe_zeige(const char* text);

// Loescht die jeweilige Zeile oder beide Zeilen.
void erste_reihe_loesche();
void zweite_reihe_loesche();
void beide_reihen_loeschen();

// Schaltet Anzeige und Hintergrundbeleuchtung gemeinsam ein oder aus.
void display_an();
void display_aus();

#endif
