#include "config.h"
u16 PIDDownRunTimeCounter=0;
u16 TempLowCounter=0;//低于120F计时
u16 TempDecreaseLowCounter=0;//下降50F开启加热棒计时
u16 SelfCheckTimeCounter=0;//此模式下计数
int InTtempSaveHigh;



u16 TEMP_Debug=0;
int InTtempSaveHigh;
u16 ResetCount=0;
u16 IgnitorDelay=0;
u8 ResetFlag=0;

u8 MinFlameFlag=0;
//Temp_GetTypeDef Temperature;

void RuningControl(Temp_GetTypeDef Temperature)	//100ms
{
	static u16 CalcuteSecond=0;
	#if 0
	/* Legacy time-based valve position controller; retained for reference only. */
	u32 target_position;
	#endif
	CalcuteSecond += 100;
	PreHeatCount=0;
	/******点火器，电磁阀****/
	  mcu1_valve_on(); //ignitor_stop();
	PID_Control();
	if(CalcuteSecond>=PID_Cycle)
	{
		CalcuteSecond=0;
		if(Temperature.InTempair<1999&&Temperature.InTempair>=32)
		{
			PID_Operation(Temperature.InTempair);
		}
	}
	#if 0
	/*
	 * Legacy iTemp_Run positioning and ResetFlag calibration.
	 * The Hall-pulse controller in AdjustValveLimitCycleTask is authoritative.
	 */
	if(iTemp_Run >= adjust_valve_position_max)
	{
		target_position = adjust_valve_position_min;
	}
	else
	{
		target_position = adjust_valve_position_max - iTemp_Run;
	}
	system_data.adjust_valve_position_set = (u16)target_position;
	
	
u32 adjust_set = system_data.adjust_valve_position_set;
u32 min_flame_threshold = 140U;
if(adjust_valve_position_max > 270U)
{
	if(adjust_set <= 270U)
	{
		adjust_set = (adjust_set * adjust_valve_position_max) / 270U;
	}
	min_flame_threshold = (140U * adjust_valve_position_max) / 270U;
}

if((adjust_set>=min_flame_threshold)&&MinFlameFlag==0)
{
	ResetFlag=1;
	MinFlameFlag=1;
	ResetCount=2*10*60;
}
else if(adjust_set<min_flame_threshold)
{
	MinFlameFlag=0;
}	
	
//	IgnitorDelay++;
//	if(IgnitorDelay>=50)
//	{
//		IgnitorDelay=100;
//		ignitor_control(ignitor_off);
//	}
//	else
//	{
//		ignitor_control(ignitor_on);
//	}
	ResetCount++;
	if(ResetCount>10*60*10)
	{
		ResetCount=0;
		ResetFlag=1;
	}
	if(ResetFlag)
	{
		TempLowCounter=0;//校验时不进行火焰检测
		if(adjust_valve_max_flag==0)
		{
			ResetFlag=0;
			adjust_valve_stop();system_data.adjust_valve_position_value=adjust_valve_position_max;system_data.adjust_valve_position_set=adjust_valve_position_max;
		}
		else
		{
			AdjustValveRunFlag=1;
			system_data.adjust_valve_position_set=adjust_valve_position_max;	//加快校准速度
			adjust_valve_cw(adjust_mot_speed_percent);//调节到最大开度				
		}	
	}
	else
	{	
		adjust_valve_open_value(system_data.adjust_valve_position_set);
	}
	#endif
	
	/*****Booster start program*****///客户要求将运行模式下点火棒关闭
	if(FSD_Flag==0)
	{
		TempLowCounter++;
		if(TempLowCounter>50)
		{
			TempLowCounter=0;
			ignitor_success_flag=0;
			SystemWorkState=WorkErr;
		}
	}
	else
	{
		TempLowCounter=0;
	}
	if(Temperature.InTempair<ThermocoupleWarningValue)
	{
		LowTempCount++;
		if(LowTempCount>5*60*10)
		{
			SystemWorkState=WorkErr;LowTempCount=0;
//			SystemErrMessage.LowTempErr=1;
		}
	}
	else
	{
		LowTempCount=0;
	}
	
	
	
//	if((Temperature.InTtempCalDis<=ThermocoupleWarningValue)||(Temperature.Thermocouple2<=ThermocoupleWarningValue))
//	{
//		if(FireState1==0) {TempLowCounter++;}//Below 120F, the heating rod keeps on for 1 minutes
//		else {work_process=start_up;}
//		TempDecreaseLowCounter=0;
//		InTtempSaveHigh=0;
//	}
//	else
//	{
//		TempLowCounter=0;	
//	}		
}

//void RuningControl(Temp_GetTypeDef Temperature)	//100ms
//{
////	static u16 CalcuteSecond=0;
////	CalcuteSecond++;

////	/******点火器，电磁阀****/
////	ignitor_stop();  mcu1_valve_on();
////	adjust_valve_open_value(system_data.adjust_valve_position_set);
////	if(system_data.InTempSet<400)
////	{
////		Pid_down=0;
////		if(Temperature.InTemp<system_data.InTempSet-60)
////		{
////			Pid_up=90;
////		}
////		else if(Temperature.InTemp<system_data.InTempSet-40)
////		{
////			Pid_up=80;
////		}
////		else if(Temperature.InTemp<system_data.InTempSet-20)
////		{
////			Pid_up=70;
////		}
////		else Pid_up=60;
////	}
////	else
////	{
////		Pid_down=0;
////		if(Temperature.InTemp<system_data.InTempSet-60)
////		{
////			Pid_up=99;
////		}
////		else if(Temperature.InTemp<system_data.InTempSet-40)
////		{
////			Pid_up=99;
////		}
////		else if(Temperature.InTemp<system_data.InTempSet-20)
////		{
////			Pid_up=98;
////		}
////		else if(Temperature.InTemp<system_data.InTempSet)
////		{
////			Pid_up=95;
////		}
////		else Pid_up=80;
////		
////	}
////	ResetCount++;
////	if(ResetCount>8*60*10)
////	{
////		ResetCount=0;
////		ResetFlag=1;
////	}
////	if(ResetFlag)
////	{
////		if(adjust_valve_max_flag==0)
////		{
////			ResetFlag=0;
////			adjust_valve_stop();system_data.adjust_valve_position_value=adjust_valve_position_max;system_data.adjust_valve_position_set=adjust_valve_position_max;
////		}
////		else
////		{
////			adjust_valve_cw(adjust_mot_speed_percent);//调节到最大开度				
////		}	
////	}
////	else
////	{
////		system_data.adjust_valve_position_set=adjust_valve_position_max-iTemp_Run;
////	}	
////	
////	if(g_bPIDRunFlag>=PID_Cycle)
////	{
////			g_bPIDRunFlag=0;
////			PID_Operation(Temperature.InTemp);
////			system_data.adjust_valve_position_set=adjust_valve_position_max-iTemp_Run;		
////		//	if(system_data.adjust_valve_position_set<80){system_data.adjust_valve_position_set=80;}
////		//	if(system_data.adjust_valve_position_set>160){system_data.adjust_valve_position_set=160;}	
////	}
////	/*****Booster start program*****///客户要求将运行模式下点火棒关闭
////////	if((Temperature.InTtempCalDis<=ThermocoupleWarningValue)||(Temperature.Thermocouple2<=ThermocoupleWarningValue))
////////	{
////////		if(TempLowCounter<10*60*1) {TempLowCounter++;}//Below 120F, the heating rod keeps on for 1 minutes
////////		else {work_process=start_up;}
////////		TempDecreaseLowCounter=0;
////////		InTtempSaveHigh=0;
////////	}
////////	else
////////	{
////////		TempLowCounter=0;	
////////	}
//////	if(flame_detect)
//////	{
//////		FireOffCount++;
//////		if(FireOffCount>30)
//////		{
//////			ErrCode=0x06;
//////			ignitor_success_flag=0;
//////			work_process=idle;
//////			SystemErrState=ErrL;
//////		}		
//////	}
//////	else FireOffCount=0;	
//}

void PidTimeFillIrq(void)
{
//	if(work_process==rtd_temp_control)
//	{
//			g_bPIDRunFlag++;
//	}
//	else if(work_process==rtd_temp_set){}
//	else
//	{
//		 g_bPIDRunFlag=PID_Cycle;

//	}

}

///**********/
//u16 Usart_Err_Times=0;

//u8 TempGetFlag=0;
//========================================================================
// 函数: u16 Temp_Get(u8 channel) 
// 描述: 温度读取 
// 参数: channel
// 返回: temp
//========================================================================
//void Temp_Get_BH66(void) 
//{
//	u16 RxNum=0;
//	u8 temp_data[8]={0xaa,0x55,0x01,0x00,0x00,0x00,0x00,0x00};
////	u8 SanTemp[5]={0xfe,0x01,0x00,0x00,0x00};
//	
//	u8 i=0;
//	
////	Usart_Temp_Detect();
//	Usart_Err_Times++;
//	if(COM2.RX_TimeOut>0){COM2.RX_TimeOut--;return;} 
//	RxNum=COM2.RX_Cnt;
//	COM2.RX_Cnt=0;

////	memset(RX2_Buffer,0x00,sizeof (RX2_Buffer));
//	if((rxd_comm1.buffer[0]==0xAA)&&(rxd_comm1.buffer[1]==0x85)&&(RxNum>4))
//	{
//		Usart_Err_Times=0;
//		Temperature.InTempair=(((u32)rxd_comm1.buffer[3]<<24)|((u32)rxd_comm1.buffer[4]<<16)|((u32)rxd_comm1.buffer[5]<<8)|(rxd_comm1.buffer[6]))/100;// fire rtd
//		Temperature.InTempstone=(((u32)rxd_comm1.buffer[7]<<24)|((u32)rxd_comm1.buffer[8]<<16)|((u32)rxd_comm1.buffer[9]<<8)|(rxd_comm1.buffer[10]))/100;
////		Temperature.ProbleC=(((u32)RX2_Buffer[3]<<24)|((u32)RX2_Buffer[4]<<16)|((u32)RX2_Buffer[5]<<8)|(RX2_Buffer[6]))/100;
////		Temperature.Proble1=(((u32)RX2_Buffer[3]<<24)|((u32)RX2_Buffer[4]<<16)|((u32)RX2_Buffer[5]<<8)|(RX2_Buffer[6]))/100;
////		Temperature.FlameSensor3=(((u32)RX2_Buffer[11]<<24)|((u32)RX2_Buffer[12]<<16)|((u32)RX2_Buffer[13]<<8)|(RX2_Buffer[14]))/100;		
//		if(Temperature.InTempair<1999)
//		{
////			Temperature.InTtempLeft1=Temperature.FlameSensor1;
//			Temperature.InTempair=Temperature.InTempair*9/5+32;
//		}
//		else
//		{
//			Temperature.InTempair=TempErr;
//		}
//		if(Temperature.InTempstone<1999)
//		{
////			Temperature.InTtempLeft2=Temperature.FlameSensor2;
//			Temperature.InTempstone=Temperature.InTempstone*9/5+32;
//		}
//		else
//		{
//			Temperature.InTempstone=TempErr;
//		}
//	}
//	
//	Temperature.InTtempp=Temperature.InTempair;
//		
////		if(Temperature.FlameSensor3<1999)
////		{
////			Temperature.InTtempRight1=Temperature.FlameSensor3;
////			Temperature.InTtempRight1=Temperature.InTtempRight1*9/5+32;
////			
////		}
////		else
////		{
////			Temperature.InTtempRight1=TempErr;
////		}
////		if(i==0){
////			lasttemp=Temperature.InTtemp;
////			i=1;
////		}
//		
////if(Temperature.InTtemp>lasttemp){
////		Temperature.InTtemp=(Temperature.InTtemp - lasttemp >= 200) ? lasttemp : Temperature.InTtemp;
////		if(Temperature.InTtemp - lasttemp < 200){
////			lasttemp=Temperature.InTtemp;
////		}
////	}
////else{
////	lasttemp=Temperature.InTtemp;
////}
////		memset(RX2_Buffer,0x00,sizeof(RX2_Buffer));
//		TX2_Send_U8(8, temp_data);
////		HAL_UART_Receive_IT(&huart1, (uint8_t *)&U1_Data, 1);//开启接收中断，每次读取一个字
//	
//}





