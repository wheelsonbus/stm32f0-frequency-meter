//STM32F0 system interface.

#ifndef SYSTEM_H_INCLUDED
#define SYSTEM_H_INCLUDED

#include <stdint.h>

typedef uint16_t system_milliseconds_t; //Time in milliseconds type.

#define SYSTEM_CLOCK_HERTZ 48e6 //Clock frequency in hertz.

void system_initialize(); //Initialize system.

void system_sleep(system_milliseconds_t milliseconds); //Sleep system for time in milliseconds.

#endif
