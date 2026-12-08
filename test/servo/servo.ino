#include <EducationLibrary.h>

/* ----- Macht der Arduino einmal am Anfang ----- */

void setup() {
  servo_anschliessen(9);  // Servosignal an Pin 9 anschliessen
}

/* --------------------------------------------- */

/* ----- Macht der Arduino, solange er Strom hat ----- */

void loop() {
  drehe_motor(SERVO_LINKS);  // Servo nach links drehen
  warte_sekunden(1);

  drehe_motor(SERVO_MITTE);  // Servo in die Mitte drehen
  warte_sekunden(1);

  drehe_motor(SERVO_RECHTS);  // Servo nach rechts drehen
  warte_sekunden(1);

  drehe_motor(45);  // Servo auf einen frei gewählten Winkel stellen
  warte_sekunden(1);
}

/* --------------------------------------------- */
