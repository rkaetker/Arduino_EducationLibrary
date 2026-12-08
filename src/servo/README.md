# Servo-Motor

Steuert einen einzelnen Servo mit einem Bewegungsbereich von 0 bis 180 Grad.

## Funktionen

- `servo_anschliessen(pin)` verbindet den Servo und stellt ihn zunächst auf 90 Grad.
- `drehe_motor(winkel)` stellt einen Winkel von 0 bis 180 ein.
- `drehe_motor(SERVO_LINKS)`, `drehe_motor(SERVO_MITTE)` und `drehe_motor(SERVO_RECHTS)` wählen 0, 90 beziehungsweise 180 Grad.

Ungültige Winkel und Aufrufe vor dem Anschließen liefern `false`; erfolgreiche Aufrufe liefern `true`. Der Servo benötigt keine Aktualisierung durch den Board-Manager.

Versorge den Servo passend zu seinen technischen Daten. Bei einer separaten Versorgung müssen Arduino und Servo-Versorgung eine gemeinsame Masse haben.

```cpp
void setup() {
  servo_anschliessen(9);
  drehe_motor(SERVO_MITTE);
}

void loop() {
  drehe_motor(45);
}
```

Benötigt die Arduino-Bibliothek `Servo`. Ein ausführbares Beispiel liegt in [`test/servo/servo.ino`](../../test/servo/servo.ino).
