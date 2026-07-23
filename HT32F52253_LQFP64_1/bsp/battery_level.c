#include "config.h"
//18650电池容量和电压对照表
u16 battery_voltage_table[13]={
 4200,     //100%                  0
 4080,     //90%                   1
 4000,     //80%                   2
 3930,     //70%    5格            3
 3870,     //60%                   4
 3820,     //50%    4格            5
 3790,     //40%                   6
 3770,     //30%                   7
 3730,     //20%    3格            8
 3700,     //15%                   9
 3680,     //10%    2格            10
 3500,      //5%     低压报警       11
 2500       //0%     低压报警       12
};
void BatteryInit(void)
{
	   u8 i;
    for(i=0;i<13;i++)
	{
		battery_voltage_table[i]=battery_voltage_table[i]*battery_num;
	}
}	

u32 battery_voltage;
u32 TypeC_adc_value=0;
u16 Battery_Percentage=0;

u32 VolTest=0;
u8 BatteryLevelGet(void)
{
	static u8  battery_level=5;
	static u8  battery_level_init_flag=1;
	static u32 battery_adc_value=0;
	
	
//	battery_adc_value=7*330*adc_value[3]/4096;
//	TypeC_adc_value=7*330*adc_value[2]/4096;
	VolTest=battery_adc_value;
//	battery_adc_value=(battery_adc_value*330*7/4096);		//正常电压范围4.5~6V
//	TypeC_adc_value=(TypeC_adc_value*330*7/4096);			//正常电压5V
	
	if(Battery_Percentage>590)
	{
		Battery_Percentage=100;
	}
	else if(battery_adc_value<450)
	{
		Battery_Percentage=0;
	}
	else
	{
		Battery_Percentage=0.7143*battery_adc_value-321.43;
	}
	
	
	if(battery_adc_value<450)
	{
		if(battery_adc_value<400)
		{
//			ErrCode=0x05;
		}
		battery_level=0;
	}
	else if(battery_adc_value<=470)
	{
		battery_level=1;
	}
	else if(battery_adc_value<=500)
	{
		battery_level=2;
	}
	else if(battery_adc_value<=520)
	{
		battery_level=3;
	}
	else
	{
		battery_level=4;
	}
   return 	 battery_level;
}







void Power_Switch(void)
{
//	Power_Switch_disen;
//	if(TypeC_adc_value>200&&VolTest>450)
//	{
//		Power_Switch_en;
//	}
//	else
//	{
//		Power_Switch_disen;
//	}
}





