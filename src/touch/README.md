# TTP223-Touch-Sensor

Liest den digitalen Ausgang eines TTP223 im üblichen aktiven-HIGH-Tasterbetrieb.

## API

- `touch_anschliessen(pin)` richtet den Eingang ein. Im Sketch wird ein Sensor unterstützt.
- `klick` wird für einen Aktualisierungsdurchlauf `true`, wenn ein kurzer Einzelklick erkannt wurde.
- `doppel_klick` wird für einen Aktualisierungsdurchlauf `true`, wenn zwei kurze Klicks erkannt wurden.
- `gedrueckt_halten` bleibt nach 700 ms Halten `true`, solange der Sensor gedrückt ist.

Der Einzelklick wird nach dem Doppelklick-Zeitfenster von 500 ms gemeldet. Der zweite Druck eines Doppelklicks muss innerhalb von 500 ms nach dem Loslassen des ersten beginnen und vor Erreichen der Haltezeit wieder losgelassen werden. Ein langer zweiter Druck löst weder einen Doppelklick noch `gedrueckt_halten` aus. Ein langer Druck ohne offenen ersten Klick löst keinen Einzelklick aus. `board_aktualisieren()` ruft die interne Sensoraktualisierung auf.

```cpp
void setup() {
  touch_anschliessen(2);
}

void loop() {
  board_aktualisieren();
  if (klick) {
    // Aktion für Einzelklick
  }
}
```

Das vollständige Beispiel steht in [`test/touch/touch.ino`](../../test/touch/touch.ino).
