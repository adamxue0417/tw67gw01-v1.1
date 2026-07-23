#include "config.h"
//ErrState SystemErrState;
//void WarningDetect(void)
//{
//	static u8 Err_timer=0;	
//	//还少一个ErL报警，在StartUpControl中
//	 if(Temperature.IntTempOriginal==TempErr)//RTD报错
//	 {
//		Err_Stop();
//		SystemErrState=ErrP;
//		ErrCode=RTD_Err;
//	 }
//	 else if(StartUpTimeFill>10)	//点火失败报错
//	 {
//		Err_Stop();
//		 StartUpTimeFill=0;
//		ErrCode=Ignitor_Fail_Err;
//	 } 
//	 else if(Temperature.InTtempCalDis>WarningTemp_ErH)//高温报警
//	 {
//		 Err_timer++;
//		 if(Err_timer>=50)
//		 {
//			 Err_timer=0;
//			 ErrCode=OverTemp_Err;
//			 Err_Stop();
//		 }
//	 }
//	else if(TypeC_adc_value<300&&batterylevel==0)//低电量报警
//	{
//	 Err_timer++;
//	 if(Err_timer>=50)
//	 {
//		Err_timer=0;
//		ErrCode=LowBattery_Err;
////		Err_Stop();
//	 }
//	}
//	else if(FireOffCount>50)//火焰熄灭
//	{
//		FireOffCount=0;
//		ErrCode=Flame_Out_Err;
//		Err_Stop();
//	}	
//	else if(Valve_Time>5*10)//Er7 气阀错误
//	{
//		Valve_Time=0;
//		ErrCode=Valve_Err;
//		Err_Stop();
//	}
//	else if(IgnitorErrCount>3*10)//Er8 点火针错误
//	{
//		IgnitorErrCount=0;
//		ErrCode=Pizeo_Err;
//		Err_Stop();
//	}
//	else if(ErrCorrespondTime>=10*10)//通信错误
//	{
//		ErrCode=Correspond_Err;
//		Err_Stop();
//	}
//	else	
//	{
//		Err_timer=0;
//	}
//	
//	if(TypeC_adc_value>=300||batterylevel!=0)//低电量报警
//	{
//		Err_timer++;
//		if(Err_timer>=50)
//		{
//			Err_timer=0;
//			ErrCode=LowBattery_Err;
//	//		Err_Stop();
//		}
//	}
//	
//	if(work_process==idle)
//	{
//		if(ErrCode==RTD_Err||ErrCode==OverTemp_Err||ErrCode==LowBattery_Err||ErrCode==Correspond_Err)
//		{
//			
//		}
//		else
//		{
////			ErrCode=0;
//		}
//	}
//}



//void Err_Stop(void)
//{
//	ignitor_success_flag=0;
//	work_process=idle;
//}


//void WarningExit(Temp_GetTypeDef Temperature)
//{
//}

//static u16 WarningTimeFill;
//void WarningControl(void)
//{
//   //转盘停止           //点火器关闭 			         //电磁调节阀关闭		
//		mot_stop();         ignitor_stop();             mcu1_valve_off();adjust_valve_stop();		
//}
//void WarningTimeFillIrq(void)
//{
//	static u16 Timer1SCounter=0;
//	if(work_process==warning)
//	{
//			if(Timer1SCounter>=1000)
//			{Timer1SCounter=0;if(WarningTimeFill>0){WarningTimeFill--;}}
//			else
//			{	Timer1SCounter++;}		
//	}
//	else
//	{
//	    Timer1SCounter=0;WarningTimeFill=900;
//	} 
//}
u32 FanErrTime=0;
u8 MODE=0;


void FAN_Detect(void)
{
	static u8 ErrTime=0;
	if(Fan_State==Control_ON)
	{
		ErrTime++;
		if(ErrTime>=10*10)
		{
			if(FanErrTime>120)
			{
				ErrTime=0;
			}
			else {
				ErrCode=0x01;
				ErrTime=0;;
				MODE=Err;
			}
			
			FanErrTime=0;
		}
	}
}
