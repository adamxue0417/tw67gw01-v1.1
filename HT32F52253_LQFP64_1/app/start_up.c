#include "config.h"

int StartUpStartTemp=0,StartUpRiseTemp=0;
u16 StartUpTimeFill=0;
u8 ignitor_success_flag;
int Thermocouple1Backup=0;
u16 StartUpKeepTempTimer=0;
u16 FireOffCount=0;
u16 LowTempCount=0;
u16 ignitor_FailTime=0;



u8 FlameStates=0;
u8 flame_detect3=0;
void Flame_Detect(void)
{
	Temperature.InTtempcompare =Temperature.InTempair;
	FlameStates=0;
	if((Temperature.InTtempcompare-Temperature.InTempair)>30)FlameStates++;
//	if(flame_detect2==0)FlameStates++;
//if(flame_detect3==1)FlameStates++;//鏉ヨ嚜MCU2鐨勪俊鍙凤紝閫氳繃涓插彛鎺ュ彈
//	return FlameStates;
}
void Ignitor_Fail(void)//鐐圭伀澶辫触鎿嶄綔
{
	ErrCode=0x02;
	PreHeatCount=0;
	ignitor_success_flag=0;
	adjust_valve_stop();
	mcu1_valve_off();
	ignitor_stop();
	FSD_OFF();
	SystemWorkState=WorkErr;
}


void Flame_Fault(void)//鐐圭伀澶辫触鎿嶄綔
{
	ErrCode=0x06;
	ignitor_success_flag=0;
	adjust_valve_stop();
	mcu1_valve_off();
	ignitor_stop();
	FSD_OFF();
	SystemWorkState=WorkErr;
}

void IgnitorOpeartion(void)//鐐圭伀鎿嶄綔
{
//	Ignitor_FB_Value();				//鐐圭伀閽堝弽棣堟娴?
//	HAL_Delay(200);
	mcu1_valve_on();				//鐢电闃€寮€鍚?
	
	ignitor_control(ignitor_on);	//鐐圭伀閽堝伐浣?
	system_data.adjust_valve_position_set=110;//璋冭妭鍒?20涓剦鍐插紑搴﹁繘琛岀偣鐏?
	adjust_valve_open_value(system_data.adjust_valve_position_set);	
}

//鎺ф俯PID涓婁笅闄愯皟鏁?
void PID_Control(void)
{
	if(system_data.InTempSet<=600)
	{
		Pid_down=0;
		if(Temperature.InTempair<system_data.InTempSet-60)
		{
			Pid_up=90;
			Pid_down=30;
		}
		else if(Temperature.InTempair<system_data.InTempSet-20)
		{
			Pid_up=85;
			Pid_down=20;
		}
		else if(Temperature.InTempair<system_data.InTempSet)
		{
			Pid_up=60;
			Pid_down=10;
		}
		else if(Temperature.InTempair>=system_data.InTempSet+10)
		{
			Pid_up=0;
		}
		else if(Temperature.InTempair>=system_data.InTempSet)
		{
			Pid_up=15;
		}
		else Pid_up=90;
	}
	else if(system_data.InTempSet<=700)
	{
		Pid_down=5;
		if(Temperature.InTempair<system_data.InTempSet-60)
		{
			Pid_up=100;
			Pid_down=70;
		}
		else if(Temperature.InTempair<system_data.InTempSet-20)
		{
			Pid_up=70;
			Pid_down=20;
		}
		else if(Temperature.InTempair<system_data.InTempSet)
		{
			Pid_up=50;
			Pid_down=20;
		}
		else if(Temperature.InTempair>=system_data.InTempSet+10)
		{
			Pid_up=10;
		}
		else if(Temperature.InTempair>=system_data.InTempSet)
		{
			Pid_up=15;
		}
		else Pid_up=90;
	}
	else if(system_data.InTempSet<=800)
	{
		Pid_down=5;
		if(Temperature.InTempair<system_data.InTempSet-60)
		{
			Pid_up=100;
			Pid_down=70;
		}
		else if(Temperature.InTempair<system_data.InTempSet-20)
		{
			Pid_up=80;
			Pid_down=50;
		}
		else if(Temperature.InTempair<system_data.InTempSet)
		{
			Pid_up=70;
			Pid_down=22;
		}
		else if(Temperature.InTempair>=system_data.InTempSet+10)
		{
			Pid_up=20;
		}
		else if(Temperature.InTempair>=system_data.InTempSet)
		{
			Pid_up=25;
		}
		else Pid_up=90;
	}
	else if(system_data.InTempSet<=850)
	{
		Pid_down=6;
		if(Temperature.InTempair<system_data.InTempSet-60)
		{
			Pid_up=100;
			Pid_down=90;
		}
		else if(Temperature.InTempair<system_data.InTempSet-20)
		{
			Pid_up=95;
			Pid_down=75;
		}
		else if(Temperature.InTempair<system_data.InTempSet)
		{
			Pid_up=85;
			Pid_down=45;
		}
		else if(Temperature.InTempair>=system_data.InTempSet+10)
		{
			Pid_up=40;
		}
		else if(Temperature.InTempair>=system_data.InTempSet)
		{
			Pid_up=55;
		}
		else Pid_up=90;
	}
	else
	{
		Pid_down=20;
		if(Temperature.InTempair<system_data.InTempSet-60)
		{
			Pid_up=100;
			Pid_down=98;
		}
		else if(Temperature.InTempair<system_data.InTempSet-20)
		{
			Pid_up=98;
			Pid_down=80;
		}
		else if(Temperature.InTempair<system_data.InTempSet)
		{
			Pid_up=90;
			Pid_down=75;
		}
		else if(Temperature.InTempair>=system_data.InTempSet)
		{
			Pid_up=60;
		}
		else Pid_up=90;
	}
	
}


void ResetStartUpControl(void)
{
//	ignitor_success_flag=0;
	StartUpTimeFill=0;
	StartUpKeepTempTimer=PID_Cycle;
}

u16 PreHeatCount=0;
u16 ResetCount1=0;
u8  ResetFlag1=0;
u8 PreFireCount=0;
u8 IgnitorWorkFlag=0;
void StartUpControlValve(void)
{
	#if 0
	/* Legacy time-based valve target; retained for reference only. */
	u32 target_position;
	#endif

	if(ignitor_success_flag == 0)
	{
		IgnitorOpeartion();
		PreFireCount=0;
		if(StartUpTimeFill<=10)
		{
			if(FSD_Flag)
			{
				ignitor_success_flag=1;
				StartUpKeepTempTimer=PID_Cycle;
				ignitor_stop();
				SystemWorkState=WorkRun;
			}
		}
		else
		{
//			Ignitor_Fail();
		}
		return;
	}

	StartUpTimeFill=0;
	PreFireCount++;
	if(PreFireCount>30)
	{
		PreFireCount=31;
		ignitor_control(ignitor_off);
		system_data.turntable_en=1;
	}

	mcu1_valve_on();
	PID_Control();
	if(StartUpKeepTempTimer>=PID_Cycle)
	{
		if(Temperature.InTempair<1999&&Temperature.InTempair>=32)
		{
			StartUpKeepTempTimer=0;
			PID_Operation(Temperature.InTempair);
		}
		#if 0
		/* Legacy ResetFlag1 calibration trigger; replaced by the Hall controller. */
		if(iTemp<=10)
		{
			ResetCount1=0;
			ResetFlag1=1;
		}
		#endif
	}

	#if 0
	/*
	 * Legacy time-based valve position and five-minute reset logic.
	 * StartUp homing is now handled by AdjustValveLimitCycleTask.
	 */
	ResetCount1++;
	if(ResetCount1>5*60*10)
	{
		ResetCount1=0;
		ResetFlag1=1;
	}

	if(iTemp_Run >= adjust_valve_position_max)
	{
		target_position = adjust_valve_position_min;
	}
	else
	{
		target_position = adjust_valve_position_max - iTemp_Run;
	}
	system_data.adjust_valve_position_set=(u16)target_position;
	Adjust_Valve_Work(system_data.adjust_valve_position_set);
	#endif

	if(FSD_Flag==0)
	{
		FireOffCount++;
	}
	else
	{
		FireOffCount=0;
	}
}
	
void StartUpTimeFillIrq(void)
{
	static u16 Timer100msCounter=0;

	if(SystemWorkState==WorkStartUp)
	{
		Timer100msCounter += 100;
		if(Timer100msCounter>=1000)
		{
			Timer100msCounter=0;
			StartUpTimeFill++;
		}
		if(ignitor_success_flag)
		{
			StartUpKeepTempTimer += 100;
		}
		else
		{
			StartUpKeepTempTimer=0;
		}
	}
	else if(SystemWorkState==WorkRun)
	{
		Timer100msCounter=0;
	}
	else
	{
		Timer100msCounter=0;
		ResetStartUpControl();
	}
}

u8 ResetErrCount=0;

void Adjust_Valve_Work(u16 Size)//璋冭妭闃€澶у皬瑙掑害璋冭妭
{
	#if 0
	/* Legacy valve position and ResetFlag calibration implementation. */
	u32 target_size = Size;
	if((adjust_valve_position_max > 270U) && (target_size <= 270U))
	{
		target_size = (target_size * adjust_valve_position_max) / 270U;
	}
	if(target_size > adjust_valve_position_max)
	{
		target_size = adjust_valve_position_max;
	}

	ResetCount++;
	if(ResetCount>10*60*10)
	{
		ResetCount=0;
		ResetFlag=1;
	}
	if(ResetFlag||target_size==adjust_valve_position_max)
	{
		FireOffCount=0;//鏍￠獙鏃朵笉杩涜鐏劙妫€娴?
		if(adjust_valve_max_flag==0)
		{
			ResetFlag=0;
			ResetErrCount=0;
			adjust_valve_stop();
			system_data.adjust_valve_position_value=adjust_valve_position_max;
		}
		else
		{
			AdjustValveRunFlag=1;
			ResetErrCount++;
			if(ResetErrCount>10*10)
			{
				ResetErrCount=0;
//				SystemErrMessage.AdjustValveErr=1;
			}
			adjust_valve_cw(10);//璋冭妭鍒版渶澶у紑搴?			
		}	
	}
	else
	{
		adjust_valve_open_value((u16)target_size);
	}
	#endif
	(void)Size;
}

u8 motor_running = 0;
void Adjust_valve_runandstop(void)
{
	motor_running = 0;
	adjust_valve_stop();
}
