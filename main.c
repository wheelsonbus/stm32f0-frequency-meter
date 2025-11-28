//STM32F0 signal frequency controller and meter.

#include "system.h"
#include "potentiometer.h"
#include "vibrator.h"
#include "frequency_meter.h"
#include "button.h"
#include "display.h"

int main() {
    system_initialize(); //Initialize system.
    potentiometer_initialize(); //Initialize potentiometer.
    vibrator_initialize(); //Initialize NE555 vibrator.
    frequency_meter_initialize(); //Initialize frequency meter.
    button_initialize(); //Initialize USER button.
    display_initialize(); //Initialize OLED display.

    //Loop infinitely.
    while (1) {
        potentiometer_update(); //Update potentiometer.
        vibrator_update(); //Update NE555 vibrator.
        display_update(); //Update OLED display.
        system_sleep(100); //Sleep for 100ms.
    }
}
