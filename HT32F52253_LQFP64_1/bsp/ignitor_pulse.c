#include "config.h"
u8  IGNITOR_CONTROL_EN ; 
void ignitor_pwm_control_en(u8 pwm_duty,u8 en)//0~10;
{
//	   static u16 t = 0;
//	   if(en)
//		 {
//			 if(pwm_duty>10){pwm_duty=10;}
//			 t++;if(t>10){t=0;}
//			 if(t<pwm_duty){ignitor_h;} else {ignitor_l;}		 
//		 }
//		 else
//		 {
//			   t=0;
//		     ignitor_l;
//		 }  
}  
void ignitor_stop(void)
{
//    IGNITOR_CONTROL_EN=0;
	ignitor_l;
}
void ignitor_control(u8 fire_switch)
{
	if(fire_switch)
	{
		ignitor_h;
	}
	else
	{
		ignitor_l;
	}
}



u32 Ignitor_Val_Detect(void)
{
//	static u32 Hot_Value=0;
//	Hot_Value=(u32)ch_env[4].vol;
//	Hot_Value=(10*Hot_Value*330/4096); //扩大十倍
//	return Hot_Value;
}

void IgnitorWarn(void)
{
//	static u32 Hot_Value=0;
//	static u16 Hot_Off_Count=0;
//	Hot_Value=Ignitor_Val_Detect();
//	if(ignitor_States)
//	{
//		if(Hot_Value<=0)
//		{
//			Hot_Off_Count++;
//			if(Hot_Off_Count>15)
//			{
//				work_process=warning;SystemErrMessage.BoardErr=1;
//				Hot_Off_Count=0;
//			}
//		}
//		else
//		{
//			Hot_Off_Count=0;
//		}
//	}
//	else
//	{
//		if(Hot_Value>=15)
//		{
//			Hot_Off_Count++;
//		}
//		else
//		{
//			Hot_Off_Count=0;
//		}
//		if(Hot_Off_Count>25)	//5s
//		{
//			work_process=warning;SystemErrMessage.BoardErr=1;
//		}
//	}
	
}





//========================================================================
// 函数: Hot_XS_YS(u8 x, u8 y)			
// 描述:点火棒
// 参数: 无
//========================================================================
void	Hot_XS_YS(u16 x, u16 y)
{
//	static u16 XSave=0;
//	static u16 YSave=0;
//	if(XSave!=x){system_data.HotXSYSCounter=0;XSave=x;}
//	if(YSave!=y){system_data.HotXSYSCounter=0;YSave=y;}
//	

//	if(system_data.HotXSYSCounter>(x+y)*10) system_data.HotXSYSCounter=0;
//	
//	if(x==0) {mcu1_valve_on();ignitor_control(ignitor_on);system_data.HotXSYSCounter=0;}
//	else if(y==0) {mcu1_valve_off();ignitor_control(ignitor_off);system_data.HotXSYSCounter=0;}
//	else
//	{
//		if(system_data.HotXSYSCounter<=x*10){mcu1_valve_on();ignitor_control(ignitor_on);} 
//		else {mcu1_valve_off();ignitor_control(ignitor_off);}
//	}
}

void HotXSYSCounterIrq(void)
{
	  static u16 Timer100mSCounter=0;
		if(work_process==rtd_temp_control)
		{
				if(Timer100mSCounter>=100)
				{Timer100mSCounter=0;system_data.HotXSYSCounter++;}
				else
				{	Timer100mSCounter++;}			
		}
		else if(work_process==rtd_temp_set){}
		else
		{
		   Timer100mSCounter=0;system_data.HotXSYSCounter=0;
		}
	 
}



//#include "config.h"
//u8  IGNITOR_CONTROL_EN ; 
//void ignitor_pwm_control_en(u8 pwm_duty,u8 en)//0~10;
//{
//   if(en)
//	 {
//		 ignitor_h;		 
//	 }
//	 else
//	 {
//		 ignitor_l;
//	 }  
//}  
//void ignitor_stop(void)
//{
//     IGNITOR_CONTROL_EN=0;
//}
//void ignitor_control(u8 fire_switch)
//{
//	if(fire_switch)
//	{
//		ignitor_h;
//	}
//	else
//	{
//		ignitor_l;
//	}
//}
//u16 IgnitorErrCount=0;
//u32 Hot_Value=0;
//void Ignitor_FB_Value(void)
//{
//	Get_Filter_ADC12bitResult();
//	Hot_Value=(u32)ch_env[5].vol;
////	Hot_Value=(u32)adc_filter(8);
//	Hot_Value=(Hot_Value*330/4096); //扩大十倍
//	if(ignitor_states)
//	{
//		if(Hot_Value<1)
//		{
//			IgnitorErrCount++;
//		}
//		else
//		{
//			IgnitorErrCount=0;
//		}
//	}
//	if(IgnitorErrCount>30)
//	{
////		IgnitorErrCount=0;
////		SystemErrState=ErrHot;
////		work_process= warning;
//	}
//}

////========================================================================
//// 函数: Hot_XS_YS(u8 x, u8 y)			
//// 描述:点火棒
//// 参数: 无
////========================================================================
//void	Hot_XS_YS(u16 x, u16 y)
//{
//	static u16 XSave=0;
//	static u16 YSave=0;
//	if(XSave!=x){system_data.HotXSYSCounter=0;XSave=x;}
//	if(YSave!=y){system_data.HotXSYSCounter=0;YSave=y;}
//	

//	if(system_data.HotXSYSCounter>(x+y)*10) system_data.HotXSYSCounter=0;
//	
//	if(x==0) {mcu1_valve_on();ignitor_control(ignitor_on);system_data.HotXSYSCounter=0;}
//	else if(y==0) {mcu1_valve_off();ignitor_control(ignitor_off);system_data.HotXSYSCounter=0;}
//	else
//	{
//		if(system_data.HotXSYSCounter<=x*10){mcu1_valve_on();ignitor_control(ignitor_on);} 
//		else {mcu1_valve_off();ignitor_control(ignitor_off);}
//	}
//}

//void HotXSYSCounterIrq(void)
//{
//	  static u16 Timer100mSCounter=0;
//		if(work_process==rtd_temp_control)
//		{
//				if(Timer100mSCounter>=100)
//				{Timer100mSCounter=0;system_data.HotXSYSCounter++;}
//				else
//				{	Timer100mSCounter++;}			
//		}
//		else if(work_process==rtd_temp_set){}
//		else
//		{
//		   Timer100mSCounter=0;system_data.HotXSYSCounter=0;
//		}
//	 
//}

