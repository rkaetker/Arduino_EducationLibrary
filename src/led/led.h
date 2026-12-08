#ifndef EDUCATION_LIBRARY_LED_H
#define EDUCATION_LIBRARY_LED_H

#include <Arduino.h>

enum LED_FUNKTION {
    an,
    aus,
    umlegen
};

// Registriert eine LED mit eindeutigem Namen und konfiguriert ihren Ausgang.
// Gibt false bei doppeltem Pin/Alias oder ungueltigem Alias zurueck.
bool led_anschliessen(uint8_t pin, const char* alias);

// Schaltet eine registrierte LED oder mit Alias "alle" alle LEDs.
bool lichtschalter(LED_FUNKTION funktion, const char* alias);

// faden(alias, dauer) pulsiert einmal und schaltet danach aus.
// faden(alias, effekt_dauer, fade_durchlauf) pulsiert bis effekt_dauer ablaeuft.
// blinken laeuft ohne Laufzeit unbegrenzt, sonst bis zur angegebenen Laufzeit.
// Die Funktionen kehren sofort zurueck; Effekte benoetigen Aktualisierung.
bool faden(const char* alias, unsigned long fade_dauer_s);
bool faden(const char* alias, unsigned long effekt_dauer_s, unsigned long fade_durchlauf_s);
bool blinken(const char* alias, unsigned long intervall_s);
bool blinken(const char* alias, unsigned long intervall_s, unsigned long laufzeit_s);

// Fuehrt alle laufenden LED-Effekte einen Schritt weiter.
void led_effekte_aktualisieren();

#endif
