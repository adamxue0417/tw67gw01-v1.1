#include "config.h"

void RuningControl(Temp_GetTypeDef Temperature);

WorkState SystemWorkState;
_work_process work_process,work_process_backups;
_system_data  system_data;


u8 ErrCode=0;
u8 BeepOnFlag=0;
u32 SecondCount=0;
void SysDataInit(void)
{
//	Temperature.InTempair=200;
	
	  system_data.fan_pwm_duty=90;
	  system_data.InTempSet=800;
	  system_data.InTempSetBackup=800;
	  system_data.MotSpeedSet=2;
	  system_data.MenuSet=4;	
	  system_data.TimerMinuteSet=5;
	  system_data.turntable_en=0;
	  system_data.TimerMinutesAct=5;
	  system_data.TimerSecondsAct=0;
		PID_Init();
	  adjust_valve_init();
}

void TempTask(void){
	UART1_test();
		UART3_test();
	Temperature.InTtempCalDis=Temperature.InTempair;
	
}	
	
void SetAutoBack(u8 clear)
{
     static u8 i=0;
	   i++;
	   if(clear){i=0;}
	   if(i>50){i=0;work_process=work_process_backups;system_data.SetIndex=0;SecondCount=0;
		 system_data.TimerMinutesAct=system_data.TimerHourSet*60+system_data.TimerMinuteSet;
		 }
} 

u8 DisplayFlashBit=0;
u8 MinFlag=0;

u8 FlashCount=0;
u8 FlashBit=0;
u8 Flashtimes=0;
void CountTime(void)
{
//	FlashCount++;
//	if(FlashCount>=5)
//	{
//		FlashCount=0;
//		FlashBit=!FlashBit;
//	}
//	if(SetTimerFlag&&ArrievedTimeFlag==0)
//	{
//		SecondCount++;
//		if(SecondCount>=60*10)
//		{
//			SecondCount=0;
//			system_data.TimerMinutesAct--;
//			if(system_data.TimerMinutesAct<=0)
//			{
//				ArrievedTimeFlag=1;
//			}
//		}
//	}
//	else
//	{		
//		SecondCount=0;
//	}
//	if(ArrievedTimeFlag&&SetTimerFlag)
//	{
////
//		if(FlashBit)
//		{
//			buzz_on;
//		}
//		else
//		{
//			buzz_off;
//			Flashtimes++;
//		}
//		if(Flashtimes>=35){SetTimerFlag=0;ArrievedTimeFlag=0;Flashtimes=0;}
//	}
}


void BeepWork(void)
{
	static u8 i=0;
	static u8 Time=0;
	
	if(i!=BeepOnFlag)
	{
		Time=30;
		FlashBit=1;
		FlashCount=0;
	}
	if(Time>0)Time--;
	else BeepOnFlag=0;
		
	if(BeepOnFlag&&Time)
	{
		if(FlashBit)
		{
			buzz_on;
		}
		else
		{
			buzz_off;
		}
	}
	else
	{
		buzz_off;
	}
	i=BeepOnFlag;
}


uint8_t flame_flag;
//Temp_GetTypeDef Temperature;
u8 testdir;

u8 batterylevel=0;
void MainControl(void)//100ms
{
//	u8 test2;
//		Power_Switch();
//	  u8 operate_flag=0;
//	  //看门狗喂狗
//	  // fwdgt_counter_reload();
//    //温度读取
	static u8 TempGetCount=10;
	if(TempGetCount>=10)
	{
		TempGetCount=0;
//		Temp_Get();
//		Temperature=ThermocoupleTempGet_Task();
	}
	else
	{
		TempGetCount++;
	}
	
//	RuningControl(Temperature);
//	   batterylevel= BatteryLevelGet();
//	 BeepWork();
//	    if(flame_detect){flame_flag=1;}else{flame_flag=0;}	
//		switch(work_process) 
//		 {
//			 case test:break;
//			 case idle:
//					Adjust_Valve_Reset();	
//				
//			 ignitor_control(ignitor_off);
//					 //转盘停止           //点火器关闭 			         //电磁调节阀关闭		
//					 mot_stop();         ignitor_stop();             
//					mcu1_valve_off();
//					iTemp_Run=0;//PID运行结果数据清零		
////					 StartUpControlValve(Temperature);	
//					SystemErrState=NoErr;//清除错误
//		 
//			 break;
//			 case start_up:
//				 
//				//转盘转动                                        //点火器+电磁调节阀PID控制
//				turntable_control(system_data.turntable_en);        StartUpControlValve(Temperature);		 
//        
//				//报警检测
////				WarningDetect(Temperature);
//			 break;		 
//			 case rtd_temp_control:
//			
//			 //转盘转动                                         //点火器+电磁调节阀PID控制
//			  turntable_control(system_data.turntable_en);       RuningControl(Temperature);   

//        //报警检测
////			  WarningDetect(Temperature);				 
//			 break;		
//			 case rtd_temp_set:
//			 
//			  //转盘转动                    			                    //点火器+电磁调节阀PID控制
//			 	turntable_control(system_data.turntable_en);   			 
//				RtdTempSetControl(Temperature);

//        //报警检测
////			  WarningDetect(Temperature);	
//			 
//        //状态机切换	
//        SetAutoBack(operate_flag);		
//			 break;				 
//			 case shutdown:

//			 break;			
//			 case warning:
//			  //按键反馈
//			  //              0:key_up         1:key_down        2:key_start          3:key_push        4:key_set       5:key_select      6:key_unite
//			  KeyRespose(KeyResposeNothing ,KeyResposeNothing ,KeyResposeNothing ,KeyResposeNothing,KeyResposeNothing,KeyResposeNothing,KeyResposeNothing,
//	                 KeyResposeNothing ,KeyResposeNothing ,KeyResposeNothing ,KeyPushLongPress ,KeyResposeNothing,KeyResposeNothing,KeyResposeNothing);	   			 
//			 
//        //转盘停止+点火器+电磁调节阀停止
//			 	WarningControl();			

//	      iTemp_Run=0;//PID运行结果数据清零			 
//			 break;			
//		 }
//		CountTime();
//		 MCU2_UART_RX();
//}
//void WorKControl(void)
//{

//\t	StartUpTimeFillIrq();

	StartUpTimeFillIrq();

switch(SystemWorkState)
	{
		 case WorkErr     :adjust_valve_stop();mcu1_valve_off();Fan_SetOnduty(Percent0);FSD_OFF();ignitor_stop();break;//SystemControlErr();break;
		 case WorkIdle    :ignitor_success_flag=0;adjust_valve_stop();mcu1_valve_off();Fan_SetOnduty(Percent0);FSD_OFF();tft_on;ignitor_stop();break;//FanPwmRun=0;MotPwmRun=0;HOT_OFF;Pull_OFF;break;
		 case WorkStartUp :
					 mcu1_valve_on();
					 fan_control(Percent0);
					 StartUpControlValve();
		 break;
		 case WorkRun     : 
					 mcu1_valve_on();
					 ignitor_stop();
					 RuningControl(Temperature);
		       fan_control(system_data.fan_pwm_duty);
		 break;//Runing(); 
		 case WorkShutDown:ignitor_success_flag=0;adjust_valve_stop();mcu1_valve_off();Fan_SetOnduty(Percent0);FSD_OFF();tft_off;ignitor_stop();break;//ShutDown();break;
		 case WorkSleep:ignitor_success_flag=0;adjust_valve_stop();mcu1_valve_off();Fan_SetOnduty(Percent0);FSD_OFF();tft_off;ignitor_stop();break;//FanPwmRun=0;MotPwmRun=0;HOT_OFF;break;
//		 case WorkSleep:break;
		 case WorkWating:ignitor_success_flag=0;adjust_valve_stop();mcu1_valve_off();Fan_SetOnduty(Percent0);FSD_OFF();ignitor_stop();break;//FanPwmRun=100;MotPwmRun=0;HOT_OFF;break;
//		 case WorkSelfCheck:   SystemControlSelfCheck();break;
		 default:break;
	}
	
	
}



