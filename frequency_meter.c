#include "frequency_meter.h"

#include "diag/trace.h"
#include "cmsis/cmsis_device.h"

#include "binary.h"
#include "system.h"

//Next edge type.
typedef enum frequency_meter_next_edge {
    FREQUENCY_METER_NEXT_EDGE_NONE,
    FREQUENCY_METER_NEXT_EDGE_FIRST_RISING,
    FREQUENCY_METER_NEXT_EDGE_SECOND_RISING
} frequency_meter_next_edge_t;

frequency_meter_source_t source; //Current source.
frequency_meter_next_edge_t next_edge; //Next edge.
frequency_meter_hertz_t hertz; //Current frequency in hertz.

void frequency_meter_initialize() {
    source = FREQUENCY_METER_SOURCE_NONE; //Disable frequency meter.
    hertz = 0; //Set frequency to 0 hertz.

    BINARY_SET_MASK(&RCC->AHBENR, RCC_AHBENR_GPIOBEN); //Enable GPIO port B clock.
    BINARY_SET_MASK(&RCC->APB2ENR, RCC_APB2ENR_SYSCFGCOMPEN); //Enable SYSCFG clock.
    BINARY_SET_MASK(&RCC->APB1ENR, RCC_APB1ENR_TIM2EN); //Enable TIM2 clock.

    //Configure GPIO port A.
    //Configure pin 2 for function generator input.
    BINARY_WRITE_BITS(&GPIOA->MODER, GPIO_MODER_MODER2_Pos, 2, 0b00); //Set mode to input.
    BINARY_WRITE_BITS(&GPIOA->PUPDR, GPIO_PUPDR_PUPDR2_Pos, 2, 0b00); //Disable pull-up and pull-down.

    //Configure pin 3 for NE555 vibrator input.
    BINARY_WRITE_BITS(&GPIOA->MODER, GPIO_MODER_MODER3_Pos, 2, 0b00); //Set mode to input.
    BINARY_WRITE_BITS(&GPIOA->PUPDR, GPIO_PUPDR_PUPDR3_Pos, 2, 0b00); //Disable pull-up and pull-down.

    //Configure EXTI line 2.
    BINARY_CLEAR_MASK(&SYSCFG->EXTICR[0], SYSCFG_EXTICR1_EXTI2); //Clear configuration.
    BINARY_SET_MASK(&SYSCFG->EXTICR[0], SYSCFG_EXTICR1_EXTI2_PB); //Set input to port B.
    BINARY_SET_MASK(&EXTI->RTSR, EXTI_RTSR_TR2); //Enable rising edge trigger.
    BINARY_CLEAR_MASK(&EXTI->FTSR, EXTI_FTSR_TR2); //Disable falling edge trigger.
    switch (source) {
    case FREQUENCY_METER_SOURCE_FUNCTION_GENERATOR: //Unmask interrupts if source is function generator.
        BINARY_SET_MASK(&EXTI->IMR, EXTI_IMR_MR2);
        break;
    default: //Mask interrupts if source is not function generator.
        BINARY_CLEAR_MASK(&EXTI->IMR, EXTI_IMR_MR2);
        break;
    }
    BINARY_SET_MASK(&EXTI->PR, EXTI_PR_PR2); //Clear pending interrupt flag.

    //Configure EXTI line 3.
    BINARY_CLEAR_MASK(&SYSCFG->EXTICR[0], SYSCFG_EXTICR1_EXTI3); //Clear configuration.
    BINARY_SET_MASK(&SYSCFG->EXTICR[0], SYSCFG_EXTICR1_EXTI3_PB); //Set input to port B.
    BINARY_SET_MASK(&EXTI->RTSR, EXTI_RTSR_TR3); //Enable rising edge trigger.
    BINARY_CLEAR_MASK(&EXTI->FTSR, EXTI_FTSR_TR3); //Disable falling edge trigger.
    switch (source) {
    case FREQUENCY_METER_SOURCE_VIBRATOR: //Unmask interrupts if source is NE555 vibrator.
        BINARY_SET_MASK(&EXTI->IMR, EXTI_IMR_MR3);
        break;
    default: //Mask interrupts if source is not NE555 vibrator.
        BINARY_CLEAR_MASK(&EXTI->IMR, EXTI_IMR_MR3);
        break;
    }
    BINARY_SET_MASK(&EXTI->PR, EXTI_PR_PR3); //Clear pending interrupt flag.

    NVIC_SetPriority(EXTI2_3_IRQn, 0); //Set EXTI line 2 and 3 interrupt request priority to highest priority.
    NVIC_EnableIRQ(EXTI2_3_IRQn); //Enable EXTI line 2 and 3 interrupt requests.

    //Configure TIM2 for period counting.
    BINARY_SET_MASK(&TIM2->CR1, TIM_CR1_ARPE); //Enable auto-reload preload.
    BINARY_SET_MASK(&TIM2->CR1, TIM_CR1_OPM); //Enable one-pulse mode.
    BINARY_SET_MASK(&TIM2->CR1, TIM_CR1_URS); //Set timer to only generate update request interrupts on counter overflow.
    BINARY_SET_MASK(&TIM2->DIER, TIM_DIER_UIE); //Enable interrupts on update events.
    TIM2->ARR = 0xFFFFFFFF; //Set auto-reload value to maximum.
    BINARY_SET_MASK(&TIM2->EGR, TIM_EGR_UG); //Trigger update event.
    NVIC_SetPriority(TIM2_IRQn, 0); //Set TIM2 interrupt request priority to highest priority.
    NVIC_EnableIRQ(TIM2_IRQn); //Enable TIM2 interrupt requests.
}

inline frequency_meter_source_t frequency_meter_get_source() {
    return source; //Return current source.
}

void frequency_meter_change_source(frequency_meter_source_t new_source) {
    BINARY_CLEAR_MASK(&TIM2->CR1, TIM_CR1_CEN); //Stop period counter.

    //Disable current source.
    switch (source) {
    case FREQUENCY_METER_SOURCE_FUNCTION_GENERATOR: //If current source is function generator:
        BINARY_CLEAR_MASK(&EXTI->IMR, EXTI_IMR_MR2); //Unmask EXTI line 2 interrupts.
        break;
    case FREQUENCY_METER_SOURCE_VIBRATOR: //If current source is NE555 vibrator:
        BINARY_CLEAR_MASK(&EXTI->IMR, EXTI_IMR_MR3); //Unmask EXTI line 3 interrupts.
        break;
    default:
        break;
    }

    //Enable new source.
    switch (new_source) {
    case FREQUENCY_METER_SOURCE_FUNCTION_GENERATOR: //If new source is function generator:
        BINARY_SET_MASK(&EXTI->IMR, EXTI_IMR_MR2); //Mask EXTI line 2 interrupts.
        EXTI->PR = EXTI_PR_PR2; //Clear EXTI line 2 pending interrupt flag.
        next_edge = FREQUENCY_METER_NEXT_EDGE_FIRST_RISING; //Set next edge to first rising.
        hertz = 0; //Set frequency to 0 hertz.
        break;
    case FREQUENCY_METER_SOURCE_VIBRATOR: //If new source is NE555 vibrator:
        BINARY_SET_MASK(&EXTI->IMR, EXTI_IMR_MR3); //Mask EXTI line 3 interrupts.
        EXTI->PR = EXTI_PR_PR3; //Clear EXTI line 3 pending interrupt flag.
        next_edge = FREQUENCY_METER_NEXT_EDGE_FIRST_RISING; //Set next edge to first rising.
        hertz = 0;
        break;
    default: //If frequency meter is to be disabled:
        next_edge = FREQUENCY_METER_NEXT_EDGE_NONE; //Disable next edge.
        break;
    }

    source = new_source; //Update source.
}

inline frequency_meter_hertz_t frequency_meter_get_hertz() {
    return hertz; //Return current frequenct in hertz.
}

void EXTI2_3_IRQHandler() {
    if (BINARY_CHECK_MASK(&EXTI->PR, EXTI_PR_PR2 | EXTI_PR_PR3)) { //If pending interrupt flag is set:
        switch (next_edge) {
        case FREQUENCY_METER_NEXT_EDGE_FIRST_RISING: //If next edge is first rising:
            BINARY_CLEAR_MASK(&TIM2->CNT, TIM_CNT_CNT); //Reset period counter.
            BINARY_SET_MASK(&TIM2->CR1, TIM_CR1_CEN); //Start period counter.
            next_edge = FREQUENCY_METER_NEXT_EDGE_SECOND_RISING; //Set next edge to second rising.
            break;
        case FREQUENCY_METER_NEXT_EDGE_SECOND_RISING: //If next edge is second rising:
            BINARY_CLEAR_MASK(&TIM2->CR1, TIM_CR1_CEN); //Stop period couter.
            float period = ((float)TIM2->CNT) / SYSTEM_CLOCK_HERTZ; //Calculate period in seconds.
            hertz = ((1.0 / period) + 0.5); //Calculate and round frequency in hertz.
            next_edge = FREQUENCY_METER_NEXT_EDGE_FIRST_RISING; //Set next edge to first rising.
            break;
        default:
            break;
        }
        EXTI->PR = EXTI_PR_PR2 | EXTI_PR_PR3; //Clear pending interrupt flag.
    }
}

void TIM2_Handler() {
    //Print debug information on period counter overflow.
    if (BINARY_CHECK_MASK(&TIM2->SR, TIM_SR_UIF)) {
        trace_printf("TIM2 Overflowed.\n");
        BINARY_CLEAR_MASK(&TIM2->SR, TIM_SR_UIF);
    }
}
