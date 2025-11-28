#include "vibrator.h"

#include <stdint.h>
#include "cmsis/cmsis_device.h"

#include "binary.h"
#include "potentiometer.h"

typedef uint16_t vibrator_dac_value_t; //DAC value type.

#define VIBRATOR_DAC_VALUE_MINIMUM ((vibrator_dac_value_t)0x880) //Minimum DAC value for NE555 vibrator control.
#define VIBRATOR_DAC_VALUE_MAXIMUM ((vibrator_dac_value_t)0xC00) //Maximum DAC value for NE555 vibrator control.
#define VIBRATOR_NORMAL_TO_DAC_VALUE(normal) ((vibrator_dac_value_t)(((normal) * (VIBRATOR_DAC_VALUE_MAXIMUM - VIBRATOR_DAC_VALUE_MINIMUM)) + VIBRATOR_DAC_VALUE_MINIMUM)) //Convert normalized value to DAC value.

void vibrator_initialize() {
    BINARY_SET_MASK(&RCC->AHBENR, RCC_AHBENR_GPIOAEN); //Enable GPIO port A clock.
    BINARY_SET_MASK(&RCC->APB1ENR, RCC_APB1ENR_DACEN); //Enable DAC clock.

    //Configure GPIO port A pin 4 for vibrator control output.
    BINARY_WRITE_BITS(&GPIOA->MODER, GPIO_MODER_MODER4_Pos, 2, 0b11); //Set mode to analog.
    BINARY_WRITE_BITS(&GPIOA->PUPDR, GPIO_PUPDR_PUPDR4_Pos, 2, 0b00); //Disable pull-up and pull-down.

    BINARY_SET_MASK(&DAC->CR, DAC_CR_EN1); //Enable DAC.
}

void vibrator_update() {
    DAC->DHR12R1 = VIBRATOR_NORMAL_TO_DAC_VALUE(potentiometer_get_normal()); //Set DAC output to potentiometer normalized value converted to DAC value.
}
