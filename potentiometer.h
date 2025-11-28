//Potentiometer interface.

#ifndef POTENTIOMETER_H_INCLUDED
#define POTENTIOMETER_H_INCLUDED

#include <stdint.h>

typedef float potentiometer_normal_t; //Normalized value type.
typedef uint16_t potentiometer_ohms_t; //Resistance in ohms type.

void potentiometer_initialize(); //Initialize potentiometer.
void potentiometer_update(); //Update potentiometer.

potentiometer_normal_t potentiometer_get_normal(); //Return current normalized value.
potentiometer_ohms_t potentiometer_get_ohms(); //Return current resistance in ohms.

#endif
