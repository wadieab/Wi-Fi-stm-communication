#include <stdio.h>
#include "stm32f303xe.h"
#include "led.h"


void led_init(void) {

    RCC->AHBENR |= 0x00020000;
    GPIOA->MODER |= 0x00000400;
    GPIOA->OTYPER &= ~0x00000020;


}
