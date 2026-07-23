//#include "config.h"   
//u8 AddrTable[16];		       //     0    1    2    3    4    5    6    7    8    9     
//u8 DigitalTubeDisplayTable[20]={0x3F,0x06,0x5B,0x4F,0x66,0x6D,0x7D,0x07,0x7F,0x6F,0x00};
//_Tm1640B Tm1640B;
//u16 num=1;
////TM1640开
//void TM_1640_Start(void)
//{
//		CLK_H;DelayNop(num);
//		DIN_H;DelayNop(num);
//		DIN_L;DelayNop(num);
//		CLK_L;DelayNop(num);
//}

////TM1640结束
//void TM_1640_Stop(void)
//{
//		DIN_L;DelayNop(num);
//		CLK_H;DelayNop(num);
//		DIN_H;DelayNop(num);
//		CLK_L;DelayNop(num);
//}

////送数据 低位先传
//void TM_1640_Send_data(u8 i)
//{
//        u8 ii;
//        u8 data;
//        data = i;
//				DIN_L;DelayNop(num);
//				CLK_L; 
//				for(ii=0;ii<8;ii++)
//				{
//						 CLK_L; DelayNop(num);
//						if(data & 0X01)
//						{
//							 DIN_H;DelayNop(num);
//						}
//						else
//						{
//							 DIN_L;DelayNop(num);
//						}
//						CLK_H; data=data>>1;
//				}
//				CLK_L; DelayNop(num);
//				DIN_L;

//}
////TM1640
//u8 BrightLevel=0x8F;
//void TM_1640_Send(void)
//{
//        unsigned char i=0;
//        TM_1640_Start();
//        TM_1640_Send_data(0X40);//写数据到显示寄存器，采用地址自动加一
//        TM_1640_Stop();
//        TM_1640_Start();
//        TM_1640_Send_data(0XC0);//显示寄存器的00H单元开始
//        
//	      for(i=0;i<16;++i){TM_1640_Send_data(Tm1640B.DisplayMapTable[i]);}
//        TM_1640_Stop();
//        TM_1640_Start();
//        TM_1640_Send_data(BrightLevel);//开显示，亮度可以通过改变低三位调节
//        TM_1640_Stop();
//}
////void DisplayInit(void)
////{						 
////   u8 i;
////	AdjustLedBackLightPWMControlData(8);
////  AdjustActualTempData(system_data.InTempSet,2,0,version,0);
////   DisplayMapRefresh();
////   HAL_Delay(1000);
////   for(i=0;i<24;i++)
////   {
////   	  Tm1640B.DisplayMapTable[i]=0x00;
////   }	 
////   DisplayMapRefresh();
////}

////void DisplayMapRefresh(void)
////{
////     Ta6932WrAllData(0xc0,12,&Tm1640B.DisplayMapTable[0],1,Tm1640B.DisplayMap.PWMBackLight);
////     Ta6932WrAllData(0xc0,12,&Tm1640B.DisplayMapTable[12],2,Tm1640B.DisplayMap.PWMBackLight);
////}
//void DisplayInit(void)
//{					 
//   u8 i;
//   AdjustLedBackLightPWMControlData(8);
//   for(i=0;i<16;i++)
//   {
//   	  Tm1640B.DisplayMapTable[i]=0xFF;
//   }
//   DisplayMapRefresh();
//   adjust_valve_init();
//   HAL_Delay(1000); 
//   for(i=0;i<16;i++)
//   {
//   	  Tm1640B.DisplayMapTable[i]=0x00;
//   }
//   buzz_on;
//   HAL_Delay(300); 
//   buzz_off;
//   DisplayMapRefresh();
//}
//void DisplayMapRefresh(void)
//{
//		 TM_1640_Send();
//}
//void LogoDisplay(void)
//{
//     Tm1640B.DisplayMap.Logo=1;
//     Tm1640B.DisplayMap.Up=3;	
//     Tm1640B.DisplayMap.Down1=1;	
//     Tm1640B.DisplayMap.Down2=1;		
//     Tm1640B.DisplayMap.StartIcon=3;	
//     Tm1640B.DisplayMap.SetIcon=3;	
//     Tm1640B.DisplayMap.SelectIcon=3;	
//     Tm1640B.DisplayMap.UnitsIcon1=1;	
//     Tm1640B.DisplayMap.UnitsIcon2=1;	
//}
//void TimerDisplay(uint16_t minutes)
//{
//  static u8 FlashTimer=0;
//      Tm1640B.DisplayMap.TimeIcon1=1;
//	    Tm1640B.DisplayMap.TimeIcon2=1;
//      Tm1640B.DisplayMap.TimeHour= DigitalTubeDisplayTable[minutes/60]; 
////      Tm1640B.DisplayMap.TimeHour= DigitalTubeDisplayTable[minutes/100]; 、
//		if(SetTimerFlag)
//		{
//			FlashTimer++;
//			if(FlashTimer<=5)
//			{
//			 Tm1640B.DisplayMap.TimeDot=1;
//			}
//			else if(FlashTimer<=10)
//			{
//			
//			 Tm1640B.DisplayMap.TimeDot=0;
//			}
//			else
//			{
//			FlashTimer=0;
//			}
//			
//		}
//		else
//	    Tm1640B.DisplayMap.TimeDot=1;	
//      Tm1640B.DisplayMap.TimeMinuteHigh= DigitalTubeDisplayTable[minutes%60/10];	
//      Tm1640B.DisplayMap.TimeMinuteLow=  DigitalTubeDisplayTable[minutes%60%10];
////      Tm1640B.DisplayMap.TimeMinuteHigh= DigitalTubeDisplayTable[minutes%100/10];	
////      Tm1640B.DisplayMap.TimeMinuteLow=  DigitalTubeDisplayTable[minutes%100%10];
//}
////ActualTemp:实际温度
////TempMode: 显示单位(F / C)
////String:当输入"nothing",则显示实际温度ActualTemp，否则显示如"SEt"，显示SEt
//void AdjustActualTempData(u16 ActualTemp,u8 TempMode,u8 SetMode,const char* String,u8 clear)
//{
//  u8 DisplayTable[10];
//	u8 Length=0;
//	u8 i=0;
//	static u8 flash_timer=0;
//	Length=strlen(String);
//	if(Length>3)
//	{
//		 if(ActualTemp>9999) ActualTemp=9999;
//		 
//		  if(SetMode==1)
//			{
//				     if(clear){flash_timer=0;}
//				     flash_timer++;
//				     if(flash_timer<5)
//						 {
//							 if(TempMode==UnitC)ActualTemp=(ActualTemp-32)*5/9;//温度转化显示
//							 if(((ActualTemp/1000)==0)&&((ActualTemp%1000/100)==0)&&((ActualTemp%1000%100/10)==0))//温度单位为个位数
//							 { 
//										Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];												 
//										Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[10];
//										Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
//										//Tm1640B.DisplayMap.ActualLow      =
//							 }
//							 else if(((ActualTemp/1000)==0)&&((ActualTemp%1000/100)==0))//温度为十位数
//							 {
//										Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];												 
//										Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[ActualTemp%1000%100/10];
//										Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
////														Tm1640B.DisplayMap.ActualLow      =
//							 }
//							 else if((ActualTemp/1000)==0)				//温度为百位
//							 {
//								Tm1640B.DisplayMap.ActualThousand = DigitalTubeDisplayTable[ActualTemp%1000/100];
////											 	DigitalTubeDisplayTable[10];												 
//								Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[ActualTemp%1000%100/10];
//								Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
////												Tm1640B.DisplayMap.ActualLow      =
//							 }											 
//							 else
//							 {
//										Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[9];												 
//										Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[9];
//										Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[9];
////										Tm1640B.DisplayMap.ActualLow      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
//							 }							 				 
//						 }
//						 else if(flash_timer<10)
//						 {
//                            Tm1640B.DisplayMap.ActualThousand=DigitalTubeDisplayTable[10];							 
//							Tm1640B.DisplayMap.ActualHundred =DigitalTubeDisplayTable[10];
//							Tm1640B.DisplayMap.ActualTen     =DigitalTubeDisplayTable[10];
//							Tm1640B.DisplayMap.ActualLow     =DigitalTubeDisplayTable[10];						 
//						 }
//						 else{flash_timer=0;}
//				     
//			}
//			else
//			{
//				     flash_timer=0;
//						 if(((ActualTemp/1000)==0)&&((ActualTemp%1000/100)==0)&&((ActualTemp%1000%100/10)==0))//个位数
//						 { 
//							Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];												 
//							Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[10];
//							Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
////							Tm1640B.DisplayMap.ActualLow      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
//						 }
//						 else if(((ActualTemp/1000)==0)&&((ActualTemp%1000/100)==0))//十位数
//						 {
//							Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];												 
//							Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[ActualTemp%1000%100/10];
//							Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
////							Tm1640B.DisplayMap.ActualLow      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
//						 }
//						 else if((ActualTemp/1000)==0)		//百位
//						 {
//									Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[ActualTemp%1000/100];											 
//									Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[ActualTemp%1000%100/10];
//									Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
////									Tm1640B.DisplayMap.ActualLow      =
//						 }											 
//						 else		
//						 {
//									Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[9];												 
//									Tm1640B.DisplayMap.ActualHundred  =DigitalTubeDisplayTable[9];
//									Tm1640B.DisplayMap.ActualTen      =DigitalTubeDisplayTable[9];
////									Tm1640B.DisplayMap.ActualLow      =DigitalTubeDisplayTable[ActualTemp%1000%100%10];
//						 }		
//			}

//	}
//	else if(Length==3)
//	{
//	   for(i=0;i<3;i++)
//		    {
//				    switch(*String)
//						{
//							case '0':DisplayTable[i]=0x3F;break;
//							case '1':DisplayTable[i]=0x06;break;
//							case '2':DisplayTable[i]=0x5B;break;
//							case '3':DisplayTable[i]=0x4F;break;
//							case '4':DisplayTable[i]=0x66;break;
//							case '5':DisplayTable[i]=0x6D;break;
//							case '6':DisplayTable[i]=0x7D;break;
//							case '7':DisplayTable[i]=0x07;break;
//							case '8':DisplayTable[i]=0x7F;break;
//							case '9':DisplayTable[i]=0x6F;break;
//							case 'A':DisplayTable[i]=0x77;break;
//						  case 'b':DisplayTable[i]=0x7C;break;
//							case 'C':DisplayTable[i]=0x39;break;
//							case 'c':DisplayTable[i]=0x58;break;
//							case 'd':DisplayTable[i]=0x5E;break;
//							case 'E':DisplayTable[i]=0x79;break;
//							case 'F':DisplayTable[i]=0x71;break;
//							case 'H':DisplayTable[i]=0x76;break;
//							case 'h':DisplayTable[i]=0x74;break;
//							case 'I':DisplayTable[i]=0x06;break;
//							case 'J':DisplayTable[i]=0x0E;break;
//							case 'L':DisplayTable[i]=0x38;break;
//							case 'n':DisplayTable[i]=0x54;break;
//							case 'N':DisplayTable[i]=0x37;break;
//							case 'o':DisplayTable[i]=0x5C;break;
//							case 'P':DisplayTable[i]=0x73;break;
//							case 'r':DisplayTable[i]=0x50;break;
//							case 'S':DisplayTable[i]=0x6D;break;
//							case 't':DisplayTable[i]=0x78;break;
//							case 'U':DisplayTable[i]=0x3E;break;
//							case 'y':DisplayTable[i]=0x6E;break;
//							case '-':DisplayTable[i]=0x40;break;
//							case ' ':DisplayTable[i]=0x00;break;
//							
//						  default:break;
//						}
//						String++;
//				}
//				Tm1640B.DisplayMap.ActualHundred=DisplayTable[0];
//	      Tm1640B.DisplayMap.ActualTen=DisplayTable[1];
//				Tm1640B.DisplayMap.ActualLow=DisplayTable[2];
//	}		    
//     if(TempMode==0) 	 //F
//	 {
//		Tm1640B.DisplayMap.ActualLow = 0x71;
//	 }
//	 else if(TempMode==1) //C
//	 {		
//		Tm1640B.DisplayMap.ActualLow = 0x39;
//	 }
//	 else	
//	 {
//	 } 
//}
////Level:0~8个等级,Level0最暗，Level8最亮
//void AdjustLedBackLightPWMControlData(u8 Level)
//{
//	switch(Level)
//	{
//		case 0:Tm1640B.DisplayMap.PWMBackLight=0x80;break;
//		case 1:Tm1640B.DisplayMap.PWMBackLight=0x88;break;
//		case 2:Tm1640B.DisplayMap.PWMBackLight=0x89;break;
//		case 3:Tm1640B.DisplayMap.PWMBackLight=0x8A;break;
//		case 4:Tm1640B.DisplayMap.PWMBackLight=0x8B;break;
//		case 5:Tm1640B.DisplayMap.PWMBackLight=0x8C;break;
//		case 6:Tm1640B.DisplayMap.PWMBackLight=0x8D;break;
//		case 7:Tm1640B.DisplayMap.PWMBackLight=0x8E;break;
//		case 8:Tm1640B.DisplayMap.PWMBackLight=0x8F;break;
//		default:break;
//	}
//} 

//void PushToIgniteDisplay(u8 display_mode)
//{
//	   if(display_mode==1){
//		     Tm1640B.DisplayMap.PushToIgniteIcon1=1;
//				 Tm1640B.DisplayMap.PushToIgniteIcon2=1;
//		 }
//		 else if(display_mode==0){
//		     Tm1640B.DisplayMap.PushToIgniteIcon1=0;
//				 Tm1640B.DisplayMap.PushToIgniteIcon2=0;	 
//		 }		 
//}

//void batteryDisplay(uint8_t battery_level)
//{
//		Tm1640B.DisplayMap.PowerIcon=3;
//	  switch(battery_level)
//		{
//			case 0:Tm1640B.DisplayMap.BatteryLevel = 0x00;break;
//			case 1:Tm1640B.DisplayMap.BatteryLevel = 0x01;break;
//			case 2:Tm1640B.DisplayMap.BatteryLevel = 0x03;break;
//			case 3:Tm1640B.DisplayMap.BatteryLevel = 0x07;break;	
//			case 4:Tm1640B.DisplayMap.BatteryLevel = 0x0F;break;
//			case 5:Tm1640B.DisplayMap.BatteryLevel = 0x1F;break;					
//		}
//}
//void MenuDisplay(uint8_t menu_mode)
//{
//			switch(menu_mode)
//			{
//				case 0:
//					Tm1640B.DisplayMap.NeapplitanDot=0;
//					Tm1640B.DisplayMap.NewYorkDot=0;	
//					Tm1640B.DisplayMap.FrozenDot=0;		 
//					Tm1640B.DisplayMap.ManualDot=0;
//				
//					Tm1640B.DisplayMap.NeapplitanIcon=0x00;
//					Tm1640B.DisplayMap.NewYorkIcon=0x00;
//					Tm1640B.DisplayMap.ManualIcon=0x00;
//					Tm1640B.DisplayMap.FrozenIcon=0x00;
//				break;
//				case 1:
//					Tm1640B.DisplayMap.NeapplitanDot=1;
//					Tm1640B.DisplayMap.NewYorkDot=0;	
//					Tm1640B.DisplayMap.FrozenDot=0;		 
//					Tm1640B.DisplayMap.ManualDot=0;	

//					Tm1640B.DisplayMap.NeapplitanIcon=0x01;
//					Tm1640B.DisplayMap.NewYorkIcon=0x01;
//					Tm1640B.DisplayMap.ManualIcon=0x01;
//					Tm1640B.DisplayMap.FrozenIcon=0x01;
//						
//				break;	
//				case 2:
//					Tm1640B.DisplayMap.NeapplitanDot=0;
//					Tm1640B.DisplayMap.NewYorkDot=1;	
//					Tm1640B.DisplayMap.FrozenDot=0;		 
//					Tm1640B.DisplayMap.ManualDot=0;	

//					Tm1640B.DisplayMap.NeapplitanIcon=0x01;
//					Tm1640B.DisplayMap.NewYorkIcon=0x01;
//					Tm1640B.DisplayMap.ManualIcon=0x01;
//					Tm1640B.DisplayMap.FrozenIcon=0x01;				
//				break;
//				case 3:
//					Tm1640B.DisplayMap.NeapplitanDot=0;
//					Tm1640B.DisplayMap.NewYorkDot=0;	
//					Tm1640B.DisplayMap.FrozenDot=1;		 
//					Tm1640B.DisplayMap.ManualDot=0;

//					Tm1640B.DisplayMap.NeapplitanIcon=0x01;
//					Tm1640B.DisplayMap.NewYorkIcon=0x01;
//					Tm1640B.DisplayMap.ManualIcon=0x01;
//					Tm1640B.DisplayMap.FrozenIcon=0x01;				
//				break;
//				case 4:
//					Tm1640B.DisplayMap.NeapplitanDot=0;
//					Tm1640B.DisplayMap.NewYorkDot=0;	
//					Tm1640B.DisplayMap.FrozenDot=0;		 
//					Tm1640B.DisplayMap.ManualDot=1;	

//					Tm1640B.DisplayMap.NeapplitanIcon=0x01;
//					Tm1640B.DisplayMap.NewYorkIcon=0x01;
//					Tm1640B.DisplayMap.ManualIcon=0x01;
//					Tm1640B.DisplayMap.FrozenIcon=0x01;				
//				break;	
//			}
//}

//void WorkStateDisplay(uint8_t work_mode)
//{
//     switch(work_mode)
//		 {
//			 case 0:
//				 Tm1640B.DisplayMap.FinishIcon=0;
//				 Tm1640B.DisplayMap.PreheatIcon=0;
//			 break;
//			 case 1:
//				 Tm1640B.DisplayMap.FinishIcon=1;
//				 Tm1640B.DisplayMap.PreheatIcon=0;				 
//			 break;			 
//			 case 2:
//				 Tm1640B.DisplayMap.FinishIcon=0;
//				 Tm1640B.DisplayMap.PreheatIcon=1;				 
//			 break;		 
//		 }
//}
//void MotorSpeedDisplay(uint8_t motor_speed)
//{

//     Tm1640B.DisplayMap.MotorSpeedLevel=DigitalTubeDisplayTable[motor_speed];

//}
//void SetDisplay(Temp_GetTypeDef temp,u8 clear)
//{
//	   static u8 flash_timer=0;
//		 flash_timer++;if(clear){flash_timer=0;}
//		 Tm1640B.DisplayMap.TimeIcon1=1;
//	   Tm1640B.DisplayMap.TimeIcon2=1;
//	   Tm1640B.DisplayMap.TimeDot=1;
//	   switch(system_data.SetIndex)
//		 {
//			 case 0:break;
//			 case 1://温度设置
//			 if(flash_timer<5)      {AdjustActualTempData(system_data.InTempSet,system_data.temperature_uints,1,"nothing",1); }
//			 else if(flash_timer<10){AdjustActualTempData(system_data.InTempSet,system_data.temperature_uints,1,"   ",1);	
//			 Tm1640B.DisplayMap.ActualThousand =DigitalTubeDisplayTable[10];		
//			 }
//			 else{flash_timer=0;}		
//			 
//       Tm1640B.DisplayMap.TimeHour= DigitalTubeDisplayTable[system_data.TimerHourSet];
//       Tm1640B.DisplayMap.TimeMinuteHigh= DigitalTubeDisplayTable[system_data.TimerMinuteSet/10];	
//       Tm1640B.DisplayMap.TimeMinuteLow=  DigitalTubeDisplayTable[system_data.TimerMinuteSet%10];	

//       Tm1640B.DisplayMap.MotorSpeedLevel=DigitalTubeDisplayTable[system_data.MotSpeedSet];			 			 
//			 break;			 	 
//			 case 2://TIMER分钟设置
//			 if(flash_timer<5)      {
//			                          Tm1640B.DisplayMap.TimeMinuteHigh= DigitalTubeDisplayTable[system_data.TimerMinuteSet/10];
//                                Tm1640B.DisplayMap.TimeMinuteLow = DigitalTubeDisplayTable[system_data.TimerMinuteSet%10];			
//                        			}
//			 else if(flash_timer<10){
//			                          Tm1640B.DisplayMap.TimeMinuteHigh =DigitalTubeDisplayTable[10];	
//				                        Tm1640B.DisplayMap.TimeMinuteLow  =DigitalTubeDisplayTable[10];	
//			                        }
//			 else{flash_timer=0;}	
//			 
//       Tm1640B.DisplayMap.TimeHour= DigitalTubeDisplayTable[system_data.TimerHourSet];		

//		   AdjustActualTempData(system_data.InTempSet,system_data.temperature_uints,1,"nothing",1);		

//       Tm1640B.DisplayMap.MotorSpeedLevel=DigitalTubeDisplayTable[system_data.MotSpeedSet];			 
//			 break;		
//			 case 3://TIMER小时设置
//			 if(flash_timer<5)      {Tm1640B.DisplayMap.TimeHour= DigitalTubeDisplayTable[system_data.TimerHourSet]; }
//			 else if(flash_timer<10){Tm1640B.DisplayMap.TimeHour =DigitalTubeDisplayTable[10];	}
//			 else{flash_timer=0;}				 
//	
//       Tm1640B.DisplayMap.TimeMinuteHigh= DigitalTubeDisplayTable[system_data.TimerMinuteSet/10];	
//       Tm1640B.DisplayMap.TimeMinuteLow=  DigitalTubeDisplayTable[system_data.TimerMinuteSet%10];	

//		   AdjustActualTempData(system_data.InTempSet,system_data.temperature_uints,1,"nothing",1);

//       Tm1640B.DisplayMap.MotorSpeedLevel=DigitalTubeDisplayTable[system_data.MotSpeedSet];					 
//			 break;				 
//			 case 4://转盘速度设置
//			 if(flash_timer<5)      {Tm1640B.DisplayMap.MotorSpeedLevel=DigitalTubeDisplayTable[system_data.MotSpeedSet];}
//			 else if(flash_timer<10){Tm1640B.DisplayMap.MotorSpeedLevel=DigitalTubeDisplayTable[10];	}
//			 else{flash_timer=0;}			
//			 
//       Tm1640B.DisplayMap.TimeHour= DigitalTubeDisplayTable[system_data.TimerHourSet];
//       Tm1640B.DisplayMap.TimeMinuteHigh= DigitalTubeDisplayTable[system_data.TimerMinuteSet/10];	
//       Tm1640B.DisplayMap.TimeMinuteLow=  DigitalTubeDisplayTable[system_data.TimerMinuteSet%10];	

//		   AdjustActualTempData(system_data.InTempSet,system_data.temperature_uints,1,"nothing",1);							 
//       break;				  
//		 }
//}
//void WorkDisplay(_work_process work_process_display,Temp_GetTypeDef temp,u8 clear) 
//{
//	  u8 i;
//	  static u8 warning_timer=0;
//	static u8 flash_timer=0;
//		 flash_timer++;if(clear){flash_timer=0;}
//	  if(system_data.temperature_uints==1){temp.InTtempCalDis=(temp.InTtempCalDis-32)*5/9;}
//    switch(work_process_display)
//		{
//		  case test:break;
//			case idle:
//			for(i=0;i<12;i++)
//			{
//				Tm1640B.DisplayMapTable[i]=0x00;
//			}	
////			  Tm1640B.DisplayMap.Logo=1;//logo灯亮	
//			SetTimerFlag=0;
//			ArrievedTimeFlag=0;
//			PushToIgniteDisplay(1);	

//			if(adjust_valve_max_flag==0)
//			{
//				adjust_valve_stop();system_data.adjust_valve_position_value=adjust_valve_position_max;system_data.adjust_valve_position_set=adjust_valve_position_max;
//			}
//			else
//			{
//				adjust_valve_cw(adjust_mot_speed_percent);//调节到最大开度				
//			}				
//			break;
//			case start_up:
//			  LogoDisplay();
//			
//			  TimerDisplay(system_data.TimerMinutesAct); //system_data.TimerMinutesAct
//				if(ignitor_success_flag)
//				{
//				 Tm1640B.DisplayMap.Logo=1;//logo灯亮	
//				}
//				else
//				{
//					if(flash_timer<5)      {Tm1640B.DisplayMap.Logo=1;;}
//					 else if(flash_timer<10){Tm1640B.DisplayMap.Logo=0;	}
//					 else{flash_timer=0;}
//				}
//				
////				if(ArrievedTimeFlag&&SetTimerFlag)
////				{
////					SetTimerFlag=0;
////				}
//				
////				Tm1640B.DisplayMap.Logo=1;//logo灯闪	
//			  PushToIgniteDisplay(1);	
//			  MotorSpeedDisplay(system_data.MotSpeedSet);
//			

//			  AdjustActualTempData(temp.InTtempCalDis,system_data.temperature_uints,2,"nothing",0);			
//			  WorkStateDisplay(2);//预热灯亮
//			
//			  MenuDisplay(system_data.MenuSet); 
// 			break;
//			case rtd_temp_control:
//			  LogoDisplay();
//			
//			  TimerDisplay(system_data.TimerMinutesAct); //system_data.TimerMinutesAct
//			
//			  PushToIgniteDisplay(1);	
//			  MotorSpeedDisplay(system_data.MotSpeedSet);
////				if(ignitor_success_flag)
////				{
////				 Tm1640B.DisplayMap.Logo=1;//logo灯亮	
////				}
////				else
////				{
////					if(flash_timer<5)      {Tm1640B.DisplayMap.Logo=1;;}
////					 else if(flash_timer<10){Tm1640B.DisplayMap.Logo=0;	}
////					 else{flash_timer=0;}
////				}
//				Tm1640B.DisplayMap.Logo=1;//logo灯亮	
//			  AdjustActualTempData(temp.InTtempCalDis,system_data.temperature_uints,2,"nothing",0);			
//			  WorkStateDisplay(1);//恒温灯亮
//			
//			  MenuDisplay(system_data.MenuSet);  
// 			break;
//			case rtd_temp_set:
//			  LogoDisplay();
//			  PushToIgniteDisplay(1);


//			  MenuDisplay(system_data.MenuSet); 
//        SetDisplay(temp,clear);		
// 			break;
//			case shutdown:
//			  for(i=0;i<12;i++)
//			  {
//					 Tm1640B.DisplayMapTable[i]=0x00;
//			  }
//			 if(ignitor_success_flag)
//			{
//			 Tm1640B.DisplayMap.Logo=1;//logo灯亮	
//			}
//			else
//			{
//				if(flash_timer<5)      {Tm1640B.DisplayMap.Logo=1;;}
//				 else if(flash_timer<10){Tm1640B.DisplayMap.Logo=0;	}
//				 else{flash_timer=0;}
//			}
//			  AdjustActualTempData(system_data.InTempSetBackup,2,0,"0FF",0);
//			break;			
//			case warning:
//				warning_timer++;
//			  if(warning_timer>10){warning_timer=0;}
//				for(i=0;i<12;i++)
//				{
//					Tm1640B.DisplayMapTable[i]=0x00;
//				}
////			  Tm1640B.DisplayMap.Logo=1;//logo灯亮				 
//				PushToIgniteDisplay(1);		
//				switch(SystemErrState)     
//				{
//						case NoErr:break;
//						case ErrHot:      if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Err",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//						case ErrMot:      if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Er2",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//						case ErrFan:    if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Er1",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//						case ErrValve:    if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Er1",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;			
//						case ErrP:        if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"ErP",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//						case ErrL:        if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"ErL",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;	
//						case ErrH:        if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"ErH",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//						case ErrBoardTemp:if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Er4",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;	
//				    case ErrThermocouple2:if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Er5",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//				    case ErrThermocouple1Unplug:if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Er6",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//				    case ErrThermocouple2Unplug:if(warning_timer<5){AdjustActualTempData(system_data.InTempSetBackup,2,0,"Er7",0);}else{AdjustActualTempData(system_data.InTempSetBackup,2,0,"   ",0);}break;
//						
//				}	
//			break;			
//		}
//}

