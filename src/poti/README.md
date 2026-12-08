# Potentiometer

Liest die Stellung eines an einem Analogpin angeschlossenen Potentiometers als Prozentwert. Die Umrechnung verwendet den Arduino-Standardbereich von 0 bis 1023.

## API

- `poti_anschliessen(pin)` richtet den analogen Eingang ein.
- `potiLesen()` nimmt direkt eine Messung vor und gibt einen gerundeten Wert von 0 bis 100 zurück.
- `poti_Wert` enthält den zuletzt durch `board_aktualisieren()` gelesenen Prozentwert.
- `poti_veraendert` ist während eines Update-Durchlaufs `true`, wenn sich der Prozentwert geändert hat. Die erste Messung nach dem Anschließen setzt nur den Startwert.

```cpp
void setup() {
  poti_anschliessen(A0);
}

void loop() {
  board_aktualisieren();
  if (poti_veraendert) {
    // poti_Wert wurde verändert
  }
}
```

Das Beispiel befindet sich in [`test/poti/poti.ino`](../../test/poti/poti.ino).
