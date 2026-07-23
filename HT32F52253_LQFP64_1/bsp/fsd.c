#include "config.h"

u8 FSD_Flag=0;

void FSD_EN(void){
//	FSD_MCU1_L;
	FSD_Flag=1;
}

void FSD_OFF(void){

//	FSD_MCU1_L;
	FSD_Flag=0;
}


