# EducationLibrary

Eine Arduino-Bibliothek mit einfachen, deutsch benannten Funktionen für den technischen Unterricht. Die Module helfen dabei, LCD, LEDs, Sensoren und einen Servo anzusteuern.

## Einbinden

```cpp
#include <EducationLibrary.h>
```

Lege den Bibliotheksordner in den `libraries`-Ordner deiner Arduino-IDE. Für die verwendete Hardware werden außerdem diese Arduino-Bibliotheken benötigt:

- `LiquidCrystal_I2C` für das I2C-LCD
- `ArduinoGraphics` und `Arduino_LED_Matrix` für die LED-Matrix
- `Servo` für den Servo-Motor

## Module

| Modul | Kurzbeschreibung | Dokumentation |
| --- | --- | --- |
| LCD | Texte und Display-Beleuchtung auf einem 16×2-I2C-LCD steuern. | [LCD-Modul](src/lcd/README.md) |
| Einzelne LEDs | LEDs anmelden, schalten, blinken und faden. | [LED-Modul](src/led/README.md) |
| LED-Matrix | Symbole, eigene 8×12-Bilder und Laufschrift anzeigen. | [LED-Matrix-Modul](src/led_matrix/README.md) |
| TTP223 | Einzelklick, Doppelklick und langes Drücken erkennen. | [Touch-Modul](src/touch/README.md) |
| Potentiometer | Stellung als Prozentwert einlesen und Änderungen erkennen. | [Potentiometer-Modul](src/poti/README.md) |
| Servo | Einen 180°-Servo auf Winkel oder Grundpositionen stellen. | [Servo-Modul](src/servo/README.md) |
| Board und Hilfen | Sensoren und Effekte zentral aktualisieren; Sekunden warten. | [Board-Modul](src/core/README.md) |

Die Modul-README-Dateien erklären die jeweiligen Anschlüsse und Funktionen. Die Beispiele zum direkten Ausprobieren liegen unter [`test/`](test/).

## Regelmäßige Aktualisierung

Für Sensoren und Effekte, die im Hintergrund laufen, rufe `board_aktualisieren()` regelmäßig in `loop()` auf. Der Servo und direkte Poti-Messungen benötigen diesen Aufruf nicht.

```cpp
void loop() {
  board_aktualisieren();

  if (klick) {
    // Reaktion auf einen kurzen Druck
  }
}
```

`board_aktualisieren()` aktualisiert derzeit TTP223, Potentiometer und LED-Effekte. Vermeide lange blockierende Abläufe, wenn Eingaben zuverlässig erkannt werden sollen.
