#include <EducationLibrary.h>

/* ----- Macht der Arduino einmal am Anfang ----- */

void setup() {
  led_anschliessen(3, "status");   // LED an Pin 3 anmelden und "status" nennen
  led_anschliessen(5, "warnung");  // LED an Pin 5 anmelden und "warnung" nennen

  lichtschalter(an, "alle");           // Alle angemeldeten LEDs einschalten
  blinken("warnung", 1, 10);           // 10 Sekunden blinken, danach ausschalten
  faden("status", 10, 4);              // 10 Sekunden faden, ein Fade-Durchlauf dauert 4 Sekunden
}

/* --------------------------------------------- */

/* ----- Macht der Arduino, solange er Strom hat ----- */

void loop() {
  led_effekte_aktualisieren();  // Laufende LED-Effekte weiterschalten
}

/* --------------------------------------------- */
