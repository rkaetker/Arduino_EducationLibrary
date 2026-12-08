# Einzelne LEDs

Melde LEDs einmal mit Pin und eindeutigem Alias an. Es können bis zu 16 LEDs registriert werden; der Alias `"alle"` ist reserviert.

## Funktionen

- `led_anschliessen(pin, alias)` richtet den Pin als Ausgang ein.
- `lichtschalter(an, alias)`, `lichtschalter(aus, alias)` oder `lichtschalter(umlegen, alias)` schalten eine LED. Mit Alias `"alle"` gilt die Aktion für alle angemeldeten LEDs.
- `faden(alias, fade_dauer_s)` führt einen Fade-Durchlauf aus: Die LED wird heller und wieder dunkler und danach ausgeschaltet.
- `faden(alias, effekt_dauer_s, fade_durchlauf_s)` wiederholt den Fade-Durchlauf, bis `effekt_dauer_s` abgelaufen ist, und schaltet die LED dann aus.
- `blinken(alias, intervall_s)` blinkt unbegrenzt; mit zusätzlicher `laufzeit_s` endet der Effekt danach und schaltet die LED aus.
- `led_effekte_aktualisieren()` aktualisiert alle laufenden Effekte. Diese Funktion wird bereits von `board_aktualisieren()` aufgerufen.

Die Effekte laufen nichtblockierend. Für `faden()` ist ein PWM-fähiger Pin erforderlich. Alle Zeitangaben sind ganze Sekunden; die Funktionen rechnen intern in Millisekunden um. `fade_durchlauf_s` beschreibt die Dauer eines vollständigen Durchlaufs von 0 auf 100 und zurück auf 0 Prozent Helligkeit. Diese Dauer ist unabhängig von der gesamten `effekt_dauer_s`. Die Funktionen zum Anmelden, Schalten und Starten der Effekte liefern `true` bei Erfolg, sonst `false`.

```cpp
void setup() {
  led_anschliessen(3, "status");
  led_anschliessen(5, "warnung");
  blinken("warnung", 1, 10);
  faden("status", 10, 4);  // 10 Sekunden Effekt, Fade-Durchlauf dauert 4 Sekunden
}

void loop() {
  board_aktualisieren();
}
```

Das Unterrichtsbeispiel befindet sich in [`test/led/led.ino`](../../test/led/led.ino).
