#include "system.h"

#include "cmsis/cmsis_device.h"

#include "binary.h"

void system_initialize() {
    //Set system clock frequency to 48MHz.
    RCC->CR &= ~(RCC_CR_PLLON); //Disable the PLL.
    while ((RCC->CR & RCC_CR_PLLRDY) != 0) {}; //Wait for the PLL to unlock.
    RCC->CFGR = 0x00280000; //Initialize the PLL for a 48-MHz system clock.
    RCC->CR |= RCC_CR_PLLON; //Enable the PLL.
    while ((RCC->CR & RCC_CR_PLLRDY) != RCC_CR_PLLRDY) {}; //Wait for the PLL to lock.
    RCC->CFGR = (RCC->CFGR & (~RCC_CFGR_SW_Msk)) | RCC_CFGR_SW_PLL; //Switch the processor to the PLL clock source.
    SystemCoreClockUpdate(); //Update the system with the new clock frequency.

    BINARY_SET_MASK(&RCC->APB1ENR, RCC_APB1ENR_TIM3EN); //Enable TIM3 clock.

    //Configure TIM3 for counting in milliseconds.
    BINARY_SET_MASK(&TIM3->CR1, TIM_CR1_OPM); //Enable one-pulse mode.
    BINARY_SET_MASK(&TIM3->CR1, TIM_CR1_URS); //Set timer to only generate update request interrupts on counter overflow.
    BINARY_SET_MASK(&TIM3->DIER, TIM_DIER_UIE); //Enable interrupts on update events.
    TIM3->PSC = (SYSTEM_CLOCK_HERTZ / 1000) - 1; //Set prescaler to count with 1ms resolution.
}

void system_sleep(system_milliseconds_t milliseconds) {
    TIM3->ARR = ms; //Set auto-reload value to number of milliseconds.
    BINARY_SET_MASK(&TIM3->EGR, TIM_EGR_UG); //Trigger update event.
    BINARY_SET_MASK(&TIM3->CR1, TIM_CR1_CEN); //Start counter.
    while (!BINARY_CHECK_MASK(&TIM3->SR, TIM_SR_UIF)) {}; //Wait until update interrupt flag is set.
    BINARY_CLEAR_MASK(&TIM3->SR, TIM_SR_UIF); //Clear update interrupt flag.
}
