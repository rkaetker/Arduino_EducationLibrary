#include <EducationLibrary.h>

const uint8_t TOUCH_PIN = 2;
const uint8_t LED_PIN = 3;
const char LED_ALIAS[] = "status";

bool halte_aktion_ausgefuehrt = false;

void setup() {
  touch_anschliessen(TOUCH_PIN);
  led_anschliessen(LED_PIN, LED_ALIAS);
}

void loop() {
  board_aktualisieren();

  if (doppel_klick) {
    blinken(LED_ALIAS, 1, 5);  // Bei Doppelklick 5 Sekunden blinken
  } else if (klick) {
    lichtschalter(umlegen, LED_ALIAS);  // Bei Einzelklick LED umschalten
  }

  if (gedrueckt_halten && !halte_aktion_ausgefuehrt) {
    faden(LED_ALIAS, 8, 2);  // Beim Halten 8 Sekunden lang mit 2-Sekunden-Zyklus faden
    halte_aktion_ausgefuehrt = true;
  } else if (!gedrueckt_halten) {
    halte_aktion_ausgefuehrt = false;
  }
}
