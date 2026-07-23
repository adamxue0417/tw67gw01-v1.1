#include "config.h"
static uint8_t buzzFlag;
void BuzzTask(void)//10ms ÂÖÑ¯ÖĞ
{
     static uint8_t BuzzTimer=0;
     if(buzzFlag)//°´¼ü·äÃùÆ÷Ãğ
     {
	  if(BuzzTimer<8){BuzzTimer++;}
	  else{BuzzTimer=0;buzz_off;buzzFlag=0;}	            
     }
		 
		UART1_analyze_data();
		UART3_analyze_data();
		UART2_analyze_data();
      
}
void BuzzOn(void)
{
		buzzFlag=1;
		buzz_on;

}
void BuzzInit(void)
{
	 buzz_on;
//     _delay(20);
     buzz_off;
}

