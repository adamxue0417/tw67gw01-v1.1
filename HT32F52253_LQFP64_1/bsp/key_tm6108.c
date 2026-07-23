//#include "config.h"
//_KeyState KeyState[KeyNumber];//0:key_power 1:key_prime 2:key_f_c 3:key_recipe  
//u8 time_remain[KeyNumber] = {0,0,0,0};	 
//u8 EnterLongPressLock[KeyNumber]= {0,0,0,0};

//u8 SetTimerFlag=0;
//u8 ArrievedTimeFlag=0;
////****************************************  
//// 函数功能：触摸按键检测，10ms检测一次
//// 入口参数：无
//// 出口参数：无  
////***************************************/  
//int touchkey_read[]={0xFF,0x00};
//u8	key_Status=0;
//u8 key_Quantity=0;
//u8 TouchButtonDetection(void)
//{
////	unsigned char i,j; 
////	static unsigned char first_run_flag=0;
////	
////	if(key_sda==0)//触摸芯片侦测到触摸键被按下时，会在Data 脚输出低电平
////	{
////		if(first_run_flag<3){first_run_flag++;}//解决错误读取数据BUG
////		else
////		{
////				for(j=0;j<2;j++)//连续读取两个字节
////				{
////					for(i=0;i<8;i++)
////					{
////						key_scl_l;//在Clock脚输入低电平时，触摸芯片准备数据
////						delay_1us(50);
////						touchkey_read[j]=touchkey_read[j]>>1;
////						key_scl_h;//Clock脚送出高电平后，主机从Data 线读取数据
////						delay_1us(50);
////						if(key_sda==1)
////						{
////							touchkey_read[j]|=0x80;
////						}
////					}
////				}		
////		}
////		key_scl_h;
////		key_sda_h;
////	}
////	key_Status=touchkey_read[0];
////	key_Quantity=touchkey_read[1];
////  return key_Status;
//}
//uint8_t key_data;
//void KeyScan(void)
//{
//	  u16 i;
//		static u8 Key0ShortFlag=0;static u8 Key1ShortFlag=0;static u8 Key2ShortFlag=0;static u8 Key3ShortFlag=0;
//		static u8 Key4ShortFlag=0;static u8 Key5ShortFlag=0;static u8 Key6ShortFlag=0;
//	  key_data=~TouchButtonDetection();
//	  for(i=0;i<KeyNumber;i++)
//		{
//				switch(i)
//				{
//					    case Key0: 
//							if (key_data&KeyUp) 
//							{
//									//HAL_Delay(10);
//									if (key_data&KeyUp) 
//									{ 
//												time_remain[i]++;
//												if (time_remain[i] < 90) 
//												{
//														{Key0ShortFlag=1;}//if(time_remain[i]<2)
//												}
//												else
//												{
//														//if(time_remain[i]>=101){time_remain[i]=101;}
//														if(time_remain[i]==100){time_remain[i]=90;Key0ShortFlag=0;KeyState[i] = LongPress;}
//												}
//									}
//							}
//							else
//							{
//								if(Key0ShortFlag){Key0ShortFlag=0;KeyState[i] = ShortPress;}
//								time_remain[i]=0;
//							 
//							}
//							break;
//							 
//						 case Key1:
//						 if (key_data&KeyDown) 
//						 {
//									//HAL_Delay(10);
//									if (key_data&KeyDown) 
//									{ 
//											time_remain[i]++;
//											if (time_remain[i] < 90) 
//											{

//													{Key1ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													//if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){time_remain[i]=90;Key1ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//             {
//							 	if(Key1ShortFlag){Key1ShortFlag=0;KeyState[i] = ShortPress;}
//						    time_remain[i]=0;
//								system_data.prime_run_state=0;
//						 }				 
//						 break;

//						 case Key2:
//						 if(key_data&KeyStart) 
//						 {
//									//HAL_Delay(10);
//									if (key_data&KeyStart) 
//									{ 
//											time_remain[i]++;
//											if (time_remain[i] < 100) 
//											{

//													{Key2ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){Key2ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//             {
//							 	if(Key2ShortFlag){Key2ShortFlag=0;KeyState[i] = ShortPress;}
//						    time_remain[i]=0;
//						 }				 
//						 break;		

//						 case Key3:
//						 if (key_data&PushToIgnitor) 
//						 {
//									//HAL_Delay(10);
//									if (key_data&PushToIgnitor) 
//									{ 
//											time_remain[i]++;
//											if (time_remain[i] < 100) 
//											{

//													{Key3ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){Key3ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//             {
//							 	if(Key3ShortFlag){Key3ShortFlag=0;KeyState[i] = ShortPress;}
//						    time_remain[i]=0;
//						 }				 
//						 break;
//						 
//						 case Key4:
//						 if (key_data&KeySet) 
//						 {
//									//HAL_Delay(10);
//									if (key_data&KeySet) 
//									{ 
//											time_remain[i]++;
//											if (time_remain[i] < 100) 
//											{

//													{Key4ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){Key4ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//             {
//							 	if(Key4ShortFlag){Key4ShortFlag=0;KeyState[i] = ShortPress;}
//						    time_remain[i]=0;
//						 }				 
//						 break;						 
//						 
//						 case Key5:
//						 if (key_data&KeySelect) 
//						 {
//									//HAL_Delay(10);
//									if (key_data&KeySelect) 
//									{ 
//											time_remain[i]++;
//											if (time_remain[i] < 100) 
//											{

//													{Key5ShortFlag=1;}//if(time_remain[i]<2)
//											}
//											else
//											{
//													if(time_remain[i]>=101){time_remain[i]=101;}
//													if(time_remain[i]==100){Key5ShortFlag=0;KeyState[i] = LongPress;}
//											}
//									}
//						 }
//						 else
//						{	
//							if(Key5ShortFlag){Key5ShortFlag=0;KeyState[i] = ShortPress;}
//							time_remain[i]=0;
//						}				 
//						 break;							 
//						 
//						 case Key6:
//						 if (key_data&KeyCF) 
//						 {
//							//HAL_Delay(10);
//							if (key_data&KeyCF) 
//							{ 
//									time_remain[i]++;
//									if (time_remain[i] < 100) 
//									{
//											{Key6ShortFlag=1;}//if(time_remain[i]<2)
//									}
//									else
//									{
//											if(time_remain[i]>=101){time_remain[i]=101;}
//											if(time_remain[i]==100){Key6ShortFlag=0;KeyState[i] = LongPress;}
//									}
//							}
//						 }
//						 else
//						 {
//							 if(Key6ShortFlag){Key6ShortFlag=0;KeyState[i] = ShortPress;}
//						     time_remain[i]=0;
//						 }				 
//						 break;	


//						 
//				}
//		}	
//}
//u8 KeyRespose(void(*Key0ShortPress)(),void(*Key1ShortPress)(),void(*Key2ShortPress)(),void(*Key3ShortPress)(),void(*Key4ShortPress)(),void(*Key5ShortPress)(),void(*Key6ShortPress)(),
//	              void(*Key0LongPress)() ,void(*Key1LongPress)() ,void(*Key2LongPress)(), void(*Key3LongPress)(), void(*Key4LongPress)() ,void(*Key5LongPress)() ,void(*Key6LongPress)() )							 
//{
//	u8 i,operate_flag=0;
//	for(i=0;i<KeyNumber;i++)
//	{
//		   switch(KeyState[i])//0:key_up 1:key_down 2:key_start 3:key_push_to_ignite 4: key_set 5: key_select 6: key_c_f
//			 {
//				 case Idle:break;
//				 case ShortPress:
//				      switch(i)//对应哪个按键短按
//							{
//								  case Key0: (*Key0ShortPress) ();operate_flag=1;break;										
//							    case Key1: (*Key1ShortPress) ();operate_flag=1;break;
//								  case Key2: (*Key2ShortPress) ();break;
//							    case Key3: (*Key3ShortPress) ();break;
//								  case Key4: (*Key4ShortPress) ();operate_flag=1;break;										
//							    case Key5: (*Key5ShortPress) ();operate_flag=1;break;
//								  case Key6: (*Key6ShortPress) ();break;				
//								  
//							}
//						  
//							KeyState[i] = Idle;
//					    break;
//				 case LongPress:
//				      switch(i)//对应哪个按键长按
//							{
//								  case Key0: (*Key0LongPress) ();operate_flag=1;break;										
//									case Key1: (*Key1LongPress) ();operate_flag=1;break;
//								  case Key2: (*Key2LongPress) ();break;
//									case Key3: (*Key3LongPress) ();break;	
//									case Key4: (*Key4LongPress) ();break;
//								  case Key5: (*Key5LongPress) ();break;
//									case Key6: (*Key6LongPress) ();break;										
//							}
//							KeyState[i] = Idle;
//							break;
//			 }	
//	}
//	return operate_flag;
//}

//void KeyResposeNothing(void){//业务逻辑

//}
//void KeyUpLongPress(void)
//{
//     switch(system_data.SetIndex)
//		 {
//			 case 1://温度设置
//              system_data.InTempSet=system_data.InTempSet+5;
//							if(system_data.InTempSet>InTempSetMax){system_data.InTempSet=InTempSetMax;}break;
//			 case 2:system_data.TimerMinuteSet++;if(system_data.TimerMinuteSet>59){system_data.TimerMinuteSet=0;}break;//TIMER分钟设置							
//			 case 3:system_data.TimerHourSet++;if(system_data.TimerHourSet>9){system_data.TimerHourSet=0;}break;//TIMER小时设置
//			 case 4:system_data.MotSpeedSet++;if(system_data.MotSpeedSet>3){system_data.MotSpeedSet=0;}break;//转盘速度设置
//			 default:break;
//		 }
////		 BuzzOn();

//}
//void KeyUpShortPress(void){//业务逻辑
//     switch(system_data.SetIndex)
//		 {
//			 case 1://温度设置
//              system_data.InTempSet=system_data.InTempSet+5;
//							if(system_data.InTempSet>InTempSetMax){system_data.InTempSet=InTempSetMax;}break;
//			 case 2:system_data.TimerMinuteSet++;if(system_data.TimerMinuteSet>59){system_data.TimerMinuteSet=0;}break;//TIMER分钟设置							
//			 case 3:system_data.TimerHourSet++;if(system_data.TimerHourSet>9){system_data.TimerHourSet=0;}break;//TIMER小时设置
//			 case 4:system_data.MotSpeedSet++;if(system_data.MotSpeedSet>3){system_data.MotSpeedSet=0;}break;//转盘速度设置
//			 default:break;
//		 }
//		 BuzzOn();
//}
//void KeyDownShortPress(void){//业务逻辑
//     switch(system_data.SetIndex)
//		 {
//			 case 1://温度设置
//					 system_data.InTempSet=system_data.InTempSet-5;
//					 if(system_data.InTempSet<InTempSetMin){system_data.InTempSet=InTempSetMin;}break;		
//			 case 2:system_data.TimerMinuteSet--;if(system_data.TimerMinuteSet<0){system_data.TimerMinuteSet=59;}break;//TIMER分钟设置					 
//			 case 3:system_data.TimerHourSet--;if(system_data.TimerHourSet<0){system_data.TimerHourSet=9;}break;//TIMER小时设置
//			 case 4:system_data.MotSpeedSet--;if(system_data.MotSpeedSet<0){system_data.MotSpeedSet=3;}break;//转盘速度设置
//			 default:break;
//		 }BuzzOn();     
//}
//void KeyDownLongPress(void)
//{
//     switch(system_data.SetIndex)
//		 {
//			 case 1://温度设置
//					 system_data.InTempSet=system_data.InTempSet-5;
//					 if(system_data.InTempSet<InTempSetMin){system_data.InTempSet=InTempSetMin;}break;		
//			 case 2:system_data.TimerMinuteSet--;if(system_data.TimerMinuteSet<0){system_data.TimerMinuteSet=59;}break;//TIMER分钟设置					 
//			 case 3:system_data.TimerHourSet--;if(system_data.TimerHourSet<0){system_data.TimerHourSet=9;}break;//TIMER小时设置
//			 case 4:system_data.MotSpeedSet--;if(system_data.MotSpeedSet<0){system_data.MotSpeedSet=3;}break;//转盘速度设置
//			 default:break;
//		 }
////		 BuzzOn();   

//}
//void KeyStartShortPress(void){//业务逻辑
//    if(system_data.turntable_en){system_data.turntable_en=0;}
//    else{system_data.turntable_en=1;} BuzzOn();
//}
//void KeyStartLongPress(void){//业务逻辑
//     system_data.TimerMinutesAct=system_data.TimerHourSet*60+system_data.TimerMinuteSet;BuzzOn();
//}
//void KeyPushShortPress(void){//业务逻辑
//     // work_process=start_up;BuzzOn();
//}
//void KeyPushLongPress(void){//业务逻辑
//      if(work_process==idle){work_process=start_up;PreHeatCount=0;}
//			else{work_process=idle;}
//			BuzzOn();     
//}
//void KeySetShortPress(void){//业务逻辑
//     if(system_data.SetIndex==0){work_process_backups=work_process;work_process=rtd_temp_set;system_data.SetIndex=1;}
//		 else if(system_data.SetIndex==1){system_data.SetIndex=2;}
//		 else if(system_data.SetIndex==2){system_data.SetIndex=3;}	   
//		 else if(system_data.SetIndex==3){system_data.SetIndex=4;}		
//		 else if(system_data.SetIndex==4){work_process=work_process_backups;SetTimerFlag=1;ArrievedTimeFlag=0;system_data.TimerMinutesAct=system_data.TimerHourSet*60+system_data.TimerMinuteSet;system_data.SetIndex=0;}				 
//	   BuzzOn(); 
//}
//void KeySelectShortPress(void){//业务逻辑
//	
//		   system_data.SetIndex=1;
//		   system_data.MenuSet++;if(system_data.MenuSet>4){system_data.MenuSet=1;}
//			 switch(system_data.MenuSet)
//			 {
//				 case 1:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=850;break;//neapplitan   
//				 case 2:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=650;break;//new york				 
//				 case 3:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=750;break;//frozen				 
//				 case 4:system_data.TimerHourSet=0;system_data.TimerMinuteSet=5;system_data.InTempSet=800;break;//manual				 
//			 }
//		   BuzzOn();
//}
//void KeyUniteShortPress(void){//业务逻辑
//     
//	   if(system_data.temperature_uints==UnitF)
//     {system_data.temperature_uints=UnitC;}
//		 else{system_data.temperature_uints=UnitF;}
//		 BuzzOn();
//}


//	
//	



