/*****************************************************************************/
/* Blinky main file                                                          */
/* All references to the datasheet are to STM's RM0316, revision 8           */
/*****************************************************************************/




#include "stm32f303xe.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "usart2.h"
#include "modemuart.h"
#include "led.h"
#include "tim.h"
#include "watcdg.h"

#define siz 10

void USART1_EXTI25_IRQHandler(){

}

struct Que {
   char comnd[200];
};

typedef struct Que que;


int adtoq(que* poin , char* cr , int prog) {
	for (int i = 0 ; i < 200 && cr[i] != '\0' ; i++)  {
		poin[prog].comnd[i] = cr[i];
	}

	if (prog + 1 == siz) {
		return 0;
	}
	return prog + 1;
}


int main(void)
{
	//NVIC_EnableIRQ(USART1_IRQn);
	USART2_init();
	modem_init();
	led_init();
	timer_init();
	dg_init();

	print("The master has started\n");

char inp[100];
char inpm[2000];

que thque[siz];
int savprog = 0;
int rdprog = 0;

int i = 0;
int snd = 0;
int pr = 0;

modem_snd("AT\r\n");


savprog = adtoq(thque , "AT+CWMODE=1\r\n" , savprog);

savprog = adtoq(thque , "AT+CWJAP=~WiFi Name~,~Pass~\r\n" , savprog);

savprog = adtoq(thque , "AT+CIPMUX=1\r\n" , savprog);
savprog = adtoq(thque , "AT+CIPSERVER=1,80\n" , savprog);




    while (1) {

    	while ((USART1->ISR & 0x00000020) == 0x00000020) { // if input flag found

    		inpm[pr] = ((char)USART1->RDR)&0x000000FF; // get first 8 bits
	       	if (pr > 2 && inpm[pr-2] == '\n' && inpm[pr-1] == 'O' && inpm[pr] == 'K') {
	       		//USART2_printCharacter('c');
	       		pr++;
	       		//USART2_printfrmodem(inpm ,pr);
	       		pr = 0;
	       		if (thque[rdprog].comnd[0] != '\0') {
	       			modem_snd(thque[rdprog].comnd);
	       			thque[rdprog].comnd[0] = '\0';
	       		}

	       		rdprog++;
	       		if (rdprog == siz) {
	       			rdprog = 0;
	       		}
	       	}

	       	if (pr > 5 && inpm[pr-5] == '\n' && inpm[pr-4] == 'E' && inpm[pr-3] == 'R' && inpm[pr-2] == 'R' && inpm[pr-1] == 'O' && inpm[pr] == 'R') {
	       		USART2_printCharacter('e');
	       		pr++;
	       		USART2_printfrmodem(inpm ,pr);
	       		pr = 0;
	        }

	       	if (pr > 4 && inpm[pr-4] == '\n' && inpm[pr-3] == 'F' && inpm[pr-2] == 'A' && inpm[pr-1] == 'I' && inpm[pr] == 'L') {
	       		USART2_printCharacter('f');
	       		pr++;
	       		USART2_printfrmodem(inpm ,pr);
	       		pr = 0;
	        }

  	       	else {
   	      		pr++;
	        }

    	}

    	while ((USART2->ISR & 0x00000020) == 0x00000020) { // if input flag found

        	inp[i] = ((char)USART2->RDR)&0x000000FF; // get first 8 bits
        	if (inp[i] == '\n') {
        		i = 0;
        		snd = 1;
        	}
        	else if(inp[i] != '*'){
        		i++;
        	}
        	else {
        		while(1) {

        		}
        	}

    	}

    	if (snd == 1) {
    		modem_snd(inp);
    		snd = 0;
    	}

    	reldg();

    }


}
