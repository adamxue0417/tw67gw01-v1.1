#include "config.h"

u16 p_key_counter=0;
//u8 PowerFlag;
void LedTask(void)
{
	static u16 g_pa_out_state = 0x0000;  // 记录 PC 端口当前输出值

// 翻转 
g_pa_out_state ^= GPIO_PIN_13;
HT_GPIOC->DOUTR = g_pa_out_state;

//   GPIO_WriteOutBits(HT_GPIOC, GPIO_PIN_13, 0);    // 设为高
	
	
}

void PowerKeyScan(void){
	if(power_key==0){
		if(p_key_counter<1000){
			p_key_counter++;
//			PowerFlag=0;//on
		}
		else{
			p_key_counter=0;
			PowerFlag=1;//off
		}
		
	}
//	else{
//		PowerFlag=0;//on
//	}
	
	if(PowerFlag==1){
		Power_en(0);
	}
	else{
		Power_en(1);
	}
}
