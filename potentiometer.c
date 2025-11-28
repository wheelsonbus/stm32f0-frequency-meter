#include "potentiometer.h"

#include "cmsis/cmsis_device.h"

#include "binary.h"

typedef uint16_t potentiometer_adc_value_t; //ADC value type.

#define POTENTIOMETER_OHMS_MINIMUM ((potentiometer_ohms_t)0) //Minimum resistance in ohms.
#define POTENTIOMETER_OHMS_MAXIMUM ((potentiometer_ohms_t)5000) //Maximum resistance in ohms.
#define POTENTIOMETER_ADC_VALUE_MINIMUM ((potentiometer_adc_value_t)0x000) //Minimum ADC value.
#define POTENTIOMETER_ADC_VALUE_MAXIMUM ((potentiometer_adc_value_t)0xFFF) //Maximum ADC value.
#define POTENTIOMETER_ADC_VALUE_TO_NORMAL(adc_value) (((float)(adc_value) - POTENTIOMETER_ADC_VALUE_MINIMUM) / (POTENTIOMETER_ADC_VALUE_MAXIMUM - POTENTIOMETER_ADC_VALUE_MINIMUM)) //Convert ADC value to normalized value.
#define POTENTIOMETER_NORMAL_TO_OHMS(normal) ((potentiometer_ohms_t)(((normal) * (POTENTIOMETER_OHMS_MAXIMUM - POTENTIOMETER_OHMS_MINIMUM)) + POTENTIOMETER_ADC_VALUE_MINIMUM)) //Convert normalized value to resistance in ohms.

potentiometer_adc_value_t adc_value; //Current ADC value.

void potentiometer_initialize() {
    BINARY_SET_MASK(&RCC->AHBENR, RCC_AHBENR_GPIOAEN); //Enable GPIO port A clock.
    BINARY_SET_MASK(&RCC->APB2ENR, RCC_APB2ENR_ADCEN); //Enable ADC clock.

    //Configure GPIO port A pin 1 for potentiometer ADC input.
    BINARY_WRITE_BITS(&GPIOA->MODER, GPIO_MODER_MODER1_Pos, 2, 0b11); //Set mode to analog.
    BINARY_WRITE_BITS(&GPIOA->PUPDR, GPIO_PUPDR_PUPDR1_Pos, 2, 0b00); //Disable pull-up and pull-down.

    //Configure ADC.
    BINARY_SET_MASK(&ADC1->CHSELR, ADC_CHSELR_CHSEL1); //Enable channel 1.
    BINARY_SET_MASK(&ADC1->SMPR, ADC_SMPR_SMP); //Set sampler time to 239.5 ADC clock cycles.
    BINARY_SET_MASK(&ADC1->CFGR1, ADC_CFGR1_OVRMOD); //Enable conversion result overwriting.
    BINARY_SET_MASK(&ADC1->CR, ADC_CR_ADEN); //Enable ADC.
    while (!BINARY_CHECK_MASK(&ADC1->ISR, ADC_ISR_ADRDY)) {}; //Wait until ADC is ready.
}

void potentiometer_update() {
    BINARY_SET_MASK(&ADC1->CR, ADC_CR_ADSTART); //Start ADC.
    while (!BINARY_CHECK_MASK(&ADC1->ISR, ADC_ISR_EOC)) {}; //Wait until end of conversion flag is set.
    BINARY_CLEAR_MASK(&ADC1->CR, ADC_ISR_EOC); //Clear end of conversion flag.
    adc_value = BINARY_GET_BITS(&ADC1->DR, ADC_DR_DATA_Pos, 16); //Store ADC value.
}

inline potentiometer_normal_t potentiometer_get_normal() {
    return POTENTIOMETER_ADC_VALUE_TO_NORMAL(adc_value); //Return current ADC value converted to normalized value.
}

inline potentiometer_ohms_t potentiometer_get_ohms() {
    return POTENTIOMETER_NORMAL_TO_OHMS(POTENTIOMETER_ADC_VALUE_TO_NORMAL(adc_value)); //Return current ADC value converted to resistance in ohms.
}
