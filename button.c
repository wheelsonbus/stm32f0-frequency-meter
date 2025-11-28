#include "button.h"

#include "cmsis/cmsis_device.h"

#include "binary.h"
#include "frequency_meter.h"

void button_initialize() {
    BINARY_SET_MASK(&RCC->AHBENR, RCC_AHBENR_GPIOAEN); //Enable GPIO port A clock.
    BINARY_SET_MASK(&RCC->APB2ENR, RCC_APB2ENR_SYSCFGCOMPEN); //Enable SYSCFG clock.

    //Configure GPIO port A pin 0 for USER button input.
    BINARY_WRITE_BITS(&GPIOA->MODER, GPIO_MODER_MODER0_Pos, 2, 0b00); //Set mode to input.
    BINARY_WRITE_BITS(&GPIOA->PUPDR, GPIO_PUPDR_PUPDR0_Pos, 2, 0b00); //Disable pull-up and pull-down.

    //Configure EXTI line 0.
    BINARY_CLEAR_MASK(&SYSCFG->EXTICR[0], SYSCFG_EXTICR1_EXTI0); //Clear configuration.
    BINARY_SET_MASK(&SYSCFG->EXTICR[0], SYSCFG_EXTICR1_EXTI0_PA); //Set input to port A.
    BINARY_SET_MASK(&EXTI->RTSR, EXTI_RTSR_TR0); //Enable rising edge trigger.
    BINARY_CLEAR_MASK(&EXTI->FTSR, EXTI_FTSR_TR0); //Disable falling edge trigger.
    BINARY_SET_MASK(&EXTI->IMR, EXTI_IMR_MR0); //Unmask interrupts.
    BINARY_SET_MASK(&EXTI->PR, EXTI_PR_PR0); //Clear pending interrupt flag.
    NVIC_SetPriority(EXTI0_1_IRQn, 3); //Set interrupt request priority to lowest priority.
    NVIC_EnableIRQ(EXTI0_1_IRQn); //Enable interrupt requests.
}

void EXTI0_1_IRQHandler() {
    if (EXTI->PR & EXTI_PR_PR0) { //If pending interrupt flag is set:
        switch (frequency_meter_get_source()) {
        case FREQUENCY_METER_SOURCE_FUNCTION_GENERATOR: //If current source is function generator:
            frequency_meter_change_source(FREQUENCY_METER_SOURCE_VIBRATOR); //Change source to NE555 vibrator.
            break;
        case FREQUENCY_METER_SOURCE_VIBRATOR: //If current source is NE555 vibrator:
            frequency_meter_change_source(FREQUENCY_METER_SOURCE_NONE); //Disable frequency meter.
            break;
        default: //If frequency meter is disabled:
            frequency_meter_change_source(FREQUENCY_METER_SOURCE_FUNCTION_GENERATOR); //Enable frequency meter and change source to function generator.
            break;
        }
        EXTI->PR = EXTI_PR_PR0; //Clear pending interrupt flag.
    }
}
