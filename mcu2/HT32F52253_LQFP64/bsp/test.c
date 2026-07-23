#include "config.h"
void LedTask(void)
{
	static u16 g_pa_out_state = 0x0000;  // 记录 PC 端口当前输出值

// 翻转 
g_pa_out_state ^= GPIO_PIN_13;
HT_GPIOC->DOUTR = g_pa_out_state;


	
}