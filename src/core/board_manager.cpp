#include "board_manager.h"

#include "../led/led.h"
#include "../poti/poti_internal.h"
#include "../touch/touch_internal.h"

void board_aktualisieren()
{
    led_effekte_aktualisieren();
    touch_sensor_aktualisieren();
    poti_aktualisieren();
}
