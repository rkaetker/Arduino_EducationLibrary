#include <EducationLibrary.h>

/* ----- Macht der Arduino einmal am Anfang ----- */

void setup() {
  touch_anschliessen(2);  // TTP223 an Pin 2 anschliessen
}

/* --------------------------------------------- */

/* ----- Macht der Arduino, solange er Strom hat ----- */

void loop() {
  board_aktualisieren();  // Touch-Sensor und LED-Effekte aktualisieren

  if (klick) {
    // Code für einen einzelnen kurzen Druck
  }

  if (doppel_klick) {
    // Code für zwei kurze Drücke
  }

  if (gedrueckt_halten) {
    // Code, der ausgeführt wird, solange der Sensor gehalten wird
  }
}

/* --------------------------------------------- */
