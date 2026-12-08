# Board-Manager und Hilfsfunktionen

Dieses Modul bündelt gemeinsame Funktionen, die nicht zu einem einzelnen Bauteil gehören.

## Board-Manager

`board_aktualisieren()` aktualisiert TTP223-Eingaben, Potentiometerwerte und laufende LED-Effekte. Rufe die Funktion möglichst einmal in jedem Durchlauf von `loop()` auf. Bei langem `delay()` oder blockierenden Ausgaben können kurze Eingaben und Änderungen übersehen werden.

## Wartefunktion

`warte_sekunden(sekunden)` hält den Sketch für die angegebene Anzahl Sekunden an. Währenddessen läuft `loop()` nicht weiter.

```cpp
void loop() {
  board_aktualisieren();
  warte_sekunden(1);
}
```
