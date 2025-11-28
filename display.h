//OLED display interface.

#ifndef DISPLAY_H_INCLUDED
#define DISPLAY_H_INCLUDED

#include <stdint.h>
#include "cmsis/cmsis_device.h"

void display_initialize(); //Initialize OLED display.
void display_update(); //Update OLED display.

#endif
