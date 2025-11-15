
#include <stdio.h>
#include "stm32f303xe.h"
#include "watcdg.h"

void dg_init(){
	IWDG->KR = 0x5555;
	IWDG->PR = 64;
	IWDG->RLR= 4E2;
	IWDG->KR = 0xCCCC;
	IWDG->KR = 0xAAAA;
}

void reldg(){
	IWDG->KR = 0xAAAA;
}

