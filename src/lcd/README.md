# LCD-Modul

Steuert ein 16×2-I2C-LCD. Die aktuelle LCD-Instanz ist auf die I2C-Adresse `0x27` eingestellt.

## Funktionen

- `lcd_start()` initialisiert das Display und schaltet die Hintergrundbeleuchtung ein.
- `erste_reihe_zeige(text)` und `zweite_reihe_zeige(text)` ersetzen den Inhalt der jeweiligen Zeile.
- `erste_reihe_loesche()` und `zweite_reihe_loesche()` löschen eine Zeile.
- `beide_reihen_loeschen()` löscht das gesamte Display.
- `display_an()` und `display_aus()` schalten Anzeige und Beleuchtung gemeinsam.

Die Textfunktionen erwarten einen C-String. Der Text sollte höchstens 16 Zeichen lang sein, damit er in eine Zeile passt.

```cpp
void setup() {
  lcd_start();
}

void loop() {
  erste_reihe_zeige("Hallo Welt!");
  zweite_reihe_zeige("LCD bereit");
}
```

Benötigt die Arduino-Bibliothek `LiquidCrystal_I2C`.
