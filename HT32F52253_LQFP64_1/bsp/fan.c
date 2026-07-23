#include "config.h"

void fan_pwm_control(u8 pwm_duty)//0~10;
{

//	   if(pwm_duty>10){pwm_duty=10;}
//	   t++;if(t>10){t=0;}
//		 if(t<=pwm_duty){fan_control_l;} else {fan_control_h;}
	   
}
void fan_power_control(u8 power_control)
{
	   if(power_control){
			 GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_11, SET);
		 GPIO_WriteOutBits(HT_GPIOC, GPIO_PIN_10, RESET);}//使能电源供电
     else{
			 GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_11, RESET);
		 GPIO_WriteOutBits(HT_GPIOC, GPIO_PIN_10, RESET);}             //失能电源供电
}

static u32 fan_frequency_calculate_timer;
void fan_speed_feedback(void)
{
     fan_frequency_calculate_timer++;
}
void fan_speed_calculate(void)
{
//     system_data.fan_frequency=fan_frequency_calculate_timer;
//	   fan_frequency_calculate_timer=0;
}

void fan_stop(void)
{
     system_data.fan_pwm_duty=0; 
	   fan_power_control(0);
     system_data.fan_run_state=0; 	   
}

void fan_control(u8 pwm_duty)//0~10;
{
     fan_power_control(1);
     system_data.fan_pwm_duty=pwm_duty; 
	   if(pwm_duty==0){system_data.fan_run_state=0;}
		 else{system_data.fan_run_state=1;}
		 Fan_SetOnduty(pwm_duty*10);
}

void fan_high_speed_on(void)//2800rpm
{
     fan_control(7);
}

void fan_low_speed_on(void)//2000rpm
{
     fan_control(5);
}



