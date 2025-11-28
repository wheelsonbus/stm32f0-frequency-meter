//Frequency meter interface.

#ifndef FREQUENCY_METER_H_INCLUDED
#define FREQUENCY_METER_H_INCLUDED

#include <stdint.h>

//Source type.
typedef enum frequency_meter_source {
    FREQUENCY_METER_SOURCE_NONE,
    FREQUENCY_METER_SOURCE_FUNCTION_GENERATOR,
    FREQUENCY_METER_SOURCE_VIBRATOR
} frequency_meter_source_t;

typedef uint32_t frequency_meter_hertz_t; //Frequency in hertz type.

void frequency_meter_initialize(); //Initialize frequency meter.

frequency_meter_source_t frequency_meter_get_source(); //Return current source.
void frequency_meter_change_source(frequency_meter_source_t new_source); //Change source.

frequency_meter_hertz_t frequency_meter_get_hertz(); //Return current frequency in hertz.


#endif
