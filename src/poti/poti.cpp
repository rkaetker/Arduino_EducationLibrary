#include "poti.h"

#include "poti_internal.h"

namespace {

const int ANALOG_MAX_WERT = 1023;
uint8_t poti_pin = 0;
bool poti_angeschlossen = false;
bool erster_messwert = true;

} // namespace

int poti_Wert = 0;
bool poti_veraendert = false;

bool poti_anschliessen(uint8_t pin)
{
    poti_pin = pin;
    pinMode(poti_pin, INPUT);
    poti_angeschlossen = true;
    erster_messwert = true;
    poti_Wert = 0;
    poti_veraendert = false;
    return true;
}

int potiLesen()
{
    if (!poti_angeschlossen) {
        return 0;
    }

    const int messwert = analogRead(poti_pin);
    const long prozent = (static_cast<long>(messwert) * 100 + ANALOG_MAX_WERT / 2)
        / ANALOG_MAX_WERT;
    if (prozent < 0) {
        return 0;
    }
    if (prozent > 100) {
        return 100;
    }
    return static_cast<int>(prozent);
}

void poti_aktualisieren()
{
    poti_veraendert = false;
    if (!poti_angeschlossen) {
        return;
    }

    const int neuer_wert = potiLesen();
    if (erster_messwert) {
        erster_messwert = false;
    } else {
        poti_veraendert = neuer_wert != poti_Wert;
    }
    poti_Wert = neuer_wert;
}
