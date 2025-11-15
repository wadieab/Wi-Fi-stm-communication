
#include <stdarg.h>
#include <stdio.h>
#include "stm32f303xe.h"
#include "modemuart.h"

void modem_init(void)
{
    // Enable GPIOB clock (p. 148 in the datasheet).
    RCC->AHBENR |= 0x00040000;
    // Enable USART1 clock.
    RCC->APB2ENR |= 0x00004000;
    // Configure GPIOB pins 6 and 7 as alternate function 7, which is USART1.
    GPIOB->MODER |= 0x0000A000;
    GPIOB->AFR[0] |= 0x77000000;
    USART1->BRR = 69;  // 8 MHz / 115200 baud rate.

    // Enable USART1 and its TX functionality.
    USART1->CR1 = 0x0000002D;


}


void modem_snd(const char *p_data) {

	while(*p_data != '\n') {
		if (*p_data == '~') {
			USART1->TDR = '"';
		}
		else {
			USART1->TDR = *p_data;
		}
		p_data++;
    	while(!(USART1->ISR & 0x00000080));

	}
	USART1->TDR = '\r';
	while(!(USART1->ISR & 0x00000080));
	USART1->TDR = '\n';
	while(!(USART1->ISR & 0x00000080));


}
