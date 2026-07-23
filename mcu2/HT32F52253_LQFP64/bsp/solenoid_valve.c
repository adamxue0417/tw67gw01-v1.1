#include "config.h"
u8  VALVE2_CONTROL ; 
u8 FlameOnFlag=0;
u8 VALVE_CONTROL_EN;
void Valve_Open(void)
{
	VALVE2_CONTROL=1;
//	VALVE_CONTROL_EN=1;
//	VALVE_CONTROL_GPIO_H;		//通知MCU2开阀
}

void Valve_Close(void)
{
	VALVE2_CONTROL=0;
//	VALVE_CONTROL_EN=0;
//	VALVE_CONTROL_GPIO_L;		//通知MCU2关阀
}

//阀门开启供电
void valve_pwm_control(u8 en)
{
	if(en)
	{
//	  Value_Hold_MCU2_PWM(90);
	  VCC_EN_MCU2_PWM(90);
	}
	else
	{
//	  Value_Hold_MCU2_PWM(0);
	  VCC_EN_MCU2_PWM(0);
	}

}

void mcu2_valve_on(void)
{
	valve_pwm_control(1);	//开启阀门供电
	valve_Err_Detect();
	Valve_Open();
	
}

void mcu2_valve_off(void)
{
	Valve_Close();		//通知MCU2关阀
	valve_pwm_control(0);	//开启阀门供电
}


u16 Valve_Time=0;
void valve_Err_Detect(void)
{
//	static u32 Valve_Vol=0;
//	if(work_process==start_up)
//	{
//		Valve_Vol=10*330*adc_value[0]/4096;
//		if(Valve_Vol<10)
//		{
//			Valve_Time++;
//		}
//		else
//		{
//			Valve_Time=0;
//		}
//	}
}
void Valve_Task(void){
   if(VALVE_CONTROL_EN){
		 mcu2_valve_on();
	 }
	 else{
		 mcu2_valve_off();
	 }
	 if(MCU2_FB==1){
		 Value_Hold_MCU2_PWM(90);
	 }
	 else{
		 Value_Hold_MCU2_PWM(0);
	 }
}	 
	
