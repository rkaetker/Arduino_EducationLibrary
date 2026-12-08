#include "led.h"

#include <limits.h>
#include <string.h>

namespace {

const uint8_t MAX_LEDS = 16;
const uint8_t MAX_ALIAS_LAENGE = 23;
const unsigned long KEINE_LAUFZEIT = 0;
const unsigned long FADE_UPDATE_MS = 10;
const char ALLE_ALIAS[] = "alle";

enum EFFEKT {
    KEIN_EFFEKT,
    FADEN_EFFEKT,
    BLINK_EFFEKT
};

struct Led {
    uint8_t pin;
    char alias[MAX_ALIAS_LAENGE + 1];
    EFFEKT effekt;
    bool an;
    unsigned long effekt_start;
    unsigned long letztes_update;
    unsigned long intervall_ms;
    unsigned long laufzeit_ms;
};

Led leds[MAX_LEDS];
uint8_t anzahl_leds = 0;

int finde_led(const char* alias)
{
    if (alias == nullptr) {
        return -1;
    }

    for (uint8_t i = 0; i < anzahl_leds; ++i) {
        if (strcmp(leds[i].alias, alias) == 0) {
            return i;
        }
    }

    return -1;
}

bool ist_alle_alias(const char* alias)
{
    return alias != nullptr && strcmp(alias, ALLE_ALIAS) == 0;
}

bool sekunden_zu_millisekunden(unsigned long sekunden, unsigned long& millisekunden)
{
    if (sekunden == 0 || sekunden > ULONG_MAX / 1000UL) {
        return false;
    }

    millisekunden = sekunden * 1000UL;
    return true;
}

void schreibe_led(Led& led, bool zustand)
{
    led.an = zustand;
    digitalWrite(led.pin, zustand ? HIGH : LOW);
}

bool starte_effekt(const char* alias, EFFEKT effekt, unsigned long intervall_ms,
                   unsigned long laufzeit_ms)
{
    const int index = finde_led(alias);
    if (index < 0 || intervall_ms == 0 || laufzeit_ms == 0) {
        return false;
    }

    Led& led = leds[index];
    led.effekt = effekt;
    led.effekt_start = millis();
    led.letztes_update = led.effekt_start;
    led.intervall_ms = intervall_ms;
    led.laufzeit_ms = laufzeit_ms;

    if (effekt == BLINK_EFFEKT) {
        schreibe_led(led, true);
    } else {
        led.an = false;
        analogWrite(led.pin, 0);
    }

    return true;
}

void schalte_alle(LED_FUNKTION funktion)
{
    for (uint8_t i = 0; i < anzahl_leds; ++i) {
        Led& led = leds[i];
        led.effekt = KEIN_EFFEKT;
        if (funktion == an) {
            schreibe_led(led, true);
        } else if (funktion == aus) {
            schreibe_led(led, false);
        } else {
            schreibe_led(led, !led.an);
        }
    }
}

} // namespace

bool led_anschliessen(uint8_t pin, const char* alias)
{
    if (alias == nullptr || alias[0] == '\0' ||
        strlen(alias) > MAX_ALIAS_LAENGE ||
        ist_alle_alias(alias) ||
        anzahl_leds >= MAX_LEDS ||
        finde_led(alias) >= 0) {
        return false;
    }

    for (uint8_t i = 0; i < anzahl_leds; ++i) {
        if (leds[i].pin == pin) {
            return false;
        }
    }

    Led& led = leds[anzahl_leds++];
    led.pin = pin;
    strcpy(led.alias, alias);
    led.effekt = KEIN_EFFEKT;
    led.an = false;
    led.effekt_start = 0;
    led.letztes_update = 0;
    led.intervall_ms = 0;
    led.laufzeit_ms = KEINE_LAUFZEIT;

    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
    return true;
}

bool lichtschalter(LED_FUNKTION funktion, const char* alias)
{
    if (funktion != an && funktion != aus && funktion != umlegen) {
        return false;
    }

    if (ist_alle_alias(alias)) {
        if (anzahl_leds == 0) {
            return false;
        }
        schalte_alle(funktion);
        return true;
    }

    const int index = finde_led(alias);
    if (index < 0) {
        return false;
    }

    Led& led = leds[index];
    led.effekt = KEIN_EFFEKT;

    switch (funktion) {
        case an:
            schreibe_led(led, true);
            return true;
        case aus:
            schreibe_led(led, false);
            return true;
        case umlegen:
            schreibe_led(led, !led.an);
            return true;
        default:
            return false;
    }
}

bool faden(const char* alias, unsigned long fade_dauer_s)
{
    unsigned long fade_dauer_ms;
    const int index = finde_led(alias);
    if (index < 0 || !sekunden_zu_millisekunden(fade_dauer_s, fade_dauer_ms)) {
        return false;
    }

    return starte_effekt(alias, FADEN_EFFEKT, fade_dauer_ms, fade_dauer_ms);
}

bool faden(const char* alias, unsigned long effekt_dauer_s,
           unsigned long fade_durchlauf_s)
{
    unsigned long effekt_dauer_ms;
    unsigned long fade_durchlauf_ms;
    if (!sekunden_zu_millisekunden(effekt_dauer_s, effekt_dauer_ms) ||
        !sekunden_zu_millisekunden(fade_durchlauf_s, fade_durchlauf_ms)) {
        return false;
    }

    return starte_effekt(alias, FADEN_EFFEKT, fade_durchlauf_ms, effekt_dauer_ms);
}

bool blinken(const char* alias, unsigned long intervall_s)
{
    unsigned long intervall_ms;
    const int index = finde_led(alias);
    if (index < 0 || !sekunden_zu_millisekunden(intervall_s, intervall_ms)) {
        return false;
    }

    Led& led = leds[index];
    led.effekt = BLINK_EFFEKT;
    led.effekt_start = millis();
    led.letztes_update = led.effekt_start;
    led.intervall_ms = intervall_ms;
    led.laufzeit_ms = KEINE_LAUFZEIT;
    schreibe_led(led, true);
    return true;
}

bool blinken(const char* alias, unsigned long intervall_s, unsigned long laufzeit_s)
{
    unsigned long intervall_ms;
    unsigned long laufzeit_ms;
    if (!sekunden_zu_millisekunden(intervall_s, intervall_ms) ||
        !sekunden_zu_millisekunden(laufzeit_s, laufzeit_ms)) {
        return false;
    }

    return starte_effekt(alias, BLINK_EFFEKT, intervall_ms, laufzeit_ms);
}

void led_effekte_aktualisieren()
{
    const unsigned long jetzt = millis();

    for (uint8_t i = 0; i < anzahl_leds; ++i) {
        Led& led = leds[i];
        if (led.effekt == KEIN_EFFEKT) {
            continue;
        }

        const unsigned long vergangen = jetzt - led.effekt_start;
        if (led.laufzeit_ms != KEINE_LAUFZEIT && vergangen >= led.laufzeit_ms) {
            const bool war_fade = led.effekt == FADEN_EFFEKT;
            led.effekt = KEIN_EFFEKT;
            if (war_fade) {
                analogWrite(led.pin, 0);
            }
            schreibe_led(led, false);
            continue;
        }

        if (led.effekt == BLINK_EFFEKT) {
            const bool soll_an_sein = ((vergangen / led.intervall_ms) % 2) == 0;
            if (soll_an_sein != led.an) {
                schreibe_led(led, soll_an_sein);
            }
        } else {
            if (jetzt - led.letztes_update < FADE_UPDATE_MS) {
                continue;
            }
            led.letztes_update = jetzt;

            const unsigned long phase_ms = vergangen % led.intervall_ms;
            const unsigned long anstieg_ms = led.intervall_ms / 2;
            const unsigned long abstieg_ms = led.intervall_ms - anstieg_ms;
            const uint8_t helligkeit = phase_ms < anstieg_ms
                ? static_cast<uint8_t>(
                    (static_cast<uint64_t>(phase_ms) * 255) / anstieg_ms)
                : static_cast<uint8_t>(
                    (static_cast<uint64_t>(led.intervall_ms - phase_ms) * 255) /
                    abstieg_ms);
            led.an = helligkeit > 0;
            analogWrite(led.pin, helligkeit);
        }
    }
}
