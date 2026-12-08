#include "touch.h"

#include "touch_internal.h"

namespace {

const unsigned long DOPPELKLICK_ZEIT_MS = 500;
const unsigned long GEDRUECKT_HALTEN_ZEIT_MS = 700;

uint8_t touch_pin = 0;
bool touch_angeschlossen = false;
bool vorher_gedrueckt = false;
bool einzelklick_offen = false;
bool zweiter_klick_laueft = false;
unsigned long druck_beginn = 0;
unsigned long einzelklick_zeit = 0;

} // namespace

bool klick = false;
bool doppel_klick = false;
bool gedrueckt_halten = false;

bool touch_anschliessen(uint8_t pin)
{
    if (touch_angeschlossen) {
        return false;
    }

    touch_pin = pin;
    pinMode(touch_pin, INPUT);
    touch_angeschlossen = true;
    vorher_gedrueckt = false;
    einzelklick_offen = false;
    zweiter_klick_laueft = false;
    klick = false;
    doppel_klick = false;
    gedrueckt_halten = false;
    return true;
}

void touch_sensor_aktualisieren()
{
    klick = false;
    doppel_klick = false;

    if (!touch_angeschlossen) {
        gedrueckt_halten = false;
        return;
    }

    const unsigned long jetzt = millis();
    const bool gedrueckt = digitalRead(touch_pin) == HIGH;
    const bool druck_begonnen = gedrueckt && !vorher_gedrueckt;
    const bool druck_beendet = !gedrueckt && vorher_gedrueckt;

    if (druck_begonnen) {
        if (einzelklick_offen &&
            jetzt - einzelklick_zeit <= DOPPELKLICK_ZEIT_MS) {
            zweiter_klick_laueft = true;
            einzelklick_offen = false;
        } else {
            if (einzelklick_offen) {
                klick = true;
                einzelklick_offen = false;
            }
            zweiter_klick_laueft = false;
        }
        druck_beginn = jetzt;
    } else if (druck_beendet) {
        const unsigned long druckdauer = jetzt - druck_beginn;
        if (druckdauer >= GEDRUECKT_HALTEN_ZEIT_MS) {
            einzelklick_offen = false;
        } else if (zweiter_klick_laueft) {
            doppel_klick = true;
            einzelklick_offen = false;
        } else {
            einzelklick_offen = true;
            einzelklick_zeit = jetzt;
        }
        zweiter_klick_laueft = false;
    }

    gedrueckt_halten = gedrueckt && !zweiter_klick_laueft &&
        jetzt - druck_beginn >= GEDRUECKT_HALTEN_ZEIT_MS;

    if (einzelklick_offen &&
        jetzt - einzelklick_zeit >= DOPPELKLICK_ZEIT_MS) {
        klick = true;
        einzelklick_offen = false;
    }

    vorher_gedrueckt = gedrueckt;
}
