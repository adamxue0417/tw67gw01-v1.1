#include "config.h"
u8  VALVE_CONTROL_EN;

#define VALVE_HOLD_DUTY               90U
#define VCCA_EN_DUTY                  90U
#define MCU2_VALVE_FB_ACTIVE_LEVEL    1U

void Valve_Open(void)
{
	VALVE_CONTROL_EN=1;
//	VALVE_CONTROL_GPIO_H;
}

void Valve_Close(void)
{
	VALVE_CONTROL_EN=0;
//	VALVE_CONTROL_GPIO_L;
}

void valve_pwm_control(u8 en)
{
	if(en)
	{
	  Value_Hold_MCU1_PWM(VALVE_HOLD_DUTY);
	  VCC_EN_MCU1_PWM(VCCA_EN_DUTY);
	}
	else
	{
	  Value_Hold_MCU1_PWM(0);
	  VCC_EN_MCU1_PWM(0);
	}
}

void mcu1_valve_on(void)
{
	valve_pwm_control(1);
	valve_Err_Detect();
	Valve_Open();
}

void mcu1_valve_off(void)
{
	Valve_Close();
	valve_pwm_control(0);
}

u16 Valve_Time=0;
void valve_Err_Detect(void)
{
//	static u16 ValveSyncErrCount = 0;
//	if(VALVE_CONTROL_EN)
//	{
//		if(ValveOpenFlag == MCU2_VALVE_FB_ACTIVE_LEVEL)
//		{
//			ValveSyncErrCount = 0;
//			Valve_Time = 0;
//		}
//		else
//		{
//			if(ValveSyncErrCount < 10 * 10)
//			{
//				ValveSyncErrCount++;
//			}
//			else
//			{
//				Valve_Time++;
//			}
//		}
//	}
//	else
//	{
//		ValveSyncErrCount = 0;
//		Valve_Time = 0;
//	}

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
