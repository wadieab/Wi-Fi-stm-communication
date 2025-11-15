#include <stdio.h>
#include "stm32f303xe.h"
#include "tim.h"

void TIM2_IRQHandler(){
	//timer handler every 1 second
	TIM2->SR &= ~0x00000001;
    GPIOA->ODR ^= 0x00000020; // Write 0x00000020 to the address 0x48000014

}

void timer_init(void) {

    RCC->APB1ENR |= 0x00000001;
    TIM2->DIER |= 0x00000001;
    TIM2->ARR = 8000000;//timer every 1 second
    TIM2->CR1 = 0x00000001;
    NVIC_EnableIRQ(TIM2_IRQn);//enable the interrupts for the timer

}


