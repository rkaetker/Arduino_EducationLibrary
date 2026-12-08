#include <EducationLibrary.h>

/* ----- Macht der Arduino einmal am Anfang ----- */

void setup() {
  poti_anschliessen(A0);  // Potentiometer an den analogen Eingang A0 anschliessen
}

/* --------------------------------------------- */

/* ----- Macht der Arduino, solange er Strom hat ----- */

void loop() {
  board_aktualisieren();  // Touch-Sensor, LED-Effekte und Potentiometer aktualisieren

  if (poti_veraendert) {
    // poti_Wert hat sich seit dem letzten Aktualisieren verändert
  }

}

/* --------------------------------------------- */
