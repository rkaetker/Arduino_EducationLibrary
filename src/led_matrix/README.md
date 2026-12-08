# LED-Matrix

Steuert die eingebaute 8×12-LED-Matrix, zum Beispiel auf einem Arduino UNO R4.

## Funktionen

- `led_matrix_start()` initialisiert die Matrix.
- `zeige(symbol)` zeigt ein eingebautes Symbol (`SMILEY`, `HERZ`, `HAUS`, `GLUEHBIRNE`, `STERN`, `WLAN`, `SCHLOSS`, `ROBOTER`, `PACMAN` oder `ALIEN`).
- `zeige(bild)` zeigt ein eigenes `byte bild[8][12]` an. `1` schaltet ein Pixel ein, `0` aus.
- `zeige(text, geschwindigkeit)` lässt einen veränderbaren C-String von rechts nach links laufen. Die Geschwindigkeit ist die Pause in Millisekunden pro Bild.
- `loeschen()` löscht die Anzeige.

Die Laufschrift läuft synchron und hält den Sketch bis zum Ende an.

```cpp
void setup() {
  led_matrix_start();
}

void loop() {
  zeige(WLAN);
  warte_sekunden(2);
}
```

Benötigt `ArduinoGraphics` und `Arduino_LED_Matrix`. Ein Beispiel mit eigenen Bildern liegt in [`test/led_matrix/`](../../test/led_matrix/).
