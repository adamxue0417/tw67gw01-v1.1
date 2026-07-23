#include "config.h"
EC11_STA ec11_int_event1 = EC11_IDLE;
static uint8_t EncoderDelay;
static uint16_t  step_left  ;
static uint16_t  step_right ;
EC11_STA ec11_int_event2 = EC11_IDLE;
static uint8_t EncoderDelay2;
static uint16_t  step_left2  ;
static uint16_t  step_right2 ;
void EC11_Clear(void)
{
	step_left = 0;
	step_right = 0;
	ec11_int_event1 = EC11_IDLE;
	step_left2 = 0;
	step_right2 = 0;
	ec11_int_event2 = EC11_IDLE;
}
//确保是否产生了EXTI Line中断									  
//left  A ↓↑												
//      B 01
//right A ↓↑
//      B 10	
void ec11MessageOutput(void)//此函数放进外部中断里
{
      if((Ec11A01== Encoder_OFF)&&(Ec11B01 == Encoder_OFF))     
      {
	  ec11_int_event1 = EC11_RIGHT;step_right+=5;
      }
      else if((Ec11A01== Encoder_OFF)&&(Ec11B01 == Encoder_ON)) 
      {
	  ec11_int_event1 = EC11_LEFT ;step_left +=5;
      }	
      if(step_left>0)//修复逆时针旋转时，转动BUG	
      {
          step_right=0;
          ec11_int_event1 = EC11_LEFT ;
      }			
}


void ec11MessageOutput2(void)
{
	if((Ec11A02== Encoder_OFF)&&(Ec11B02 == Encoder_OFF))     
      {
	  ec11_int_event2 = EC11_RIGHT;step_right2+=5;
      }
      else if((Ec11A02== Encoder_OFF)&&(Ec11B02 == Encoder_ON)) 
      {
	  ec11_int_event2 = EC11_LEFT ;step_left2 +=5;
      }	
      if(step_left2>0)//修复逆时针旋转时，转动BUG	
      {
          step_right2=0;
          ec11_int_event2 = EC11_LEFT ;
      }
}
	
//========================================================================
// 函数: void EC11_KEY_Scan(int mode)
// 描述: 按键扫描程序.
// 参数: int mode
// 返回: 无.
//========================================================================
void EC11_KEY_Scan(void)
{	
      if ( step_left >= 20) {
              ec11_int_event1 = EC11_LEFT_FAST;
      }
      if ( step_right >= 20) {
              ec11_int_event1 = EC11_RIGHT_FAST;
      }
      step_left = 0;
      step_right = 0;
			
			if ( step_left2 >= 20) {
              ec11_int_event2 = EC11_LEFT_FAST;
      }
      if ( step_right2 >= 20) {
              ec11_int_event2 = EC11_RIGHT_FAST;
      }
      step_left2 = 0;
      step_right2 = 0;
}

void EC11_BUT_Scan(void)
{	
      static int time_remain = 0;	
      static uint8_t OutputEC11_BUT_LONGFlag=0;
      EncoderDelay=50;
      if (Ec11Button1 == Encoder_OFF) 
      {
            delay_ms(10);
            if (Ec11Button1 == Encoder_OFF) 
            {
                    if(time_remain < EncoderDelay)
                    {
                            time_remain++;OutputEC11_BUT_LONGFlag=1;
                    } 
                    else 
                    {
                             if(OutputEC11_BUT_LONGFlag){OutputEC11_BUT_LONGFlag=0;ec11_int_event1 = EC11_BUT_LONG;}
                    }		
            }
      }
      else
      {	 
          if((time_remain<EncoderDelay)&&(0<time_remain)){time_remain=0;ec11_int_event1 = EC11_BUT;}  
          else if (time_remain >= EncoderDelay) {time_remain=0;} 																	 
          else {}	
      }		
			
			
			static int time_remain2 = 0;	
      static uint8_t OutputEC11_BUT2_LONGFlag=0;
      EncoderDelay2=50;
      if (Ec11Button2 == Encoder_OFF) 
      {
            delay_ms(10);
            if (Ec11Button2 == Encoder_OFF) 
            {
                    if(time_remain2 < EncoderDelay2)
                    {
                            time_remain2++;OutputEC11_BUT2_LONGFlag=1;
                    } 
                    else 
                    {
                             if(OutputEC11_BUT2_LONGFlag){OutputEC11_BUT2_LONGFlag=0;ec11_int_event2 = EC11_BUT_LONG;}
                    }		
            }
      }
      else
      {	 
          if((time_remain2<EncoderDelay2)&&(0<time_remain2)){time_remain2=0;ec11_int_event2 = EC11_BUT;}  
          else if (time_remain2 >= EncoderDelay2) {time_remain2=0;} 																	 
          else {}	
      }		
}
void Ec11EncoderScan(void)
{
     EC11_KEY_Scan();
     EC11_BUT_Scan();
}
u8 Ec11Respose1(void(*EcllLeftSlowRespose)(),void(*EcllRightSlowRespose)(),void(*EcllButtonShortRespose)(),void(*EcllButtonLongRespose)(),void(*EcllLeftFastRespose)(),void(*EcllRightFastRespose)())	
{
	    u8 operate_flag=0;
      switch(ec11_int_event1)
      {
          case EC11_IDLE:operate_flag=0;break;
          case EC11_LEFT:ec11_int_event1=EC11_IDLE;
          (*EcllLeftSlowRespose)();
				  operate_flag=1;
          break;
          case EC11_RIGHT:ec11_int_event1=EC11_IDLE;
          (*EcllRightSlowRespose)();	
				  operate_flag=1;				
          break; 	
          case EC11_BUT:ec11_int_event1=EC11_IDLE; 	 
          (*EcllButtonShortRespose)();
				  operate_flag=1;
          break;
          case EC11_BUT_LONG:ec11_int_event1=EC11_IDLE;
          (*EcllButtonLongRespose)();
				  operate_flag=1;
          break; 
          case EC11_LEFT_FAST:ec11_int_event1=EC11_IDLE;								
          (*EcllLeftFastRespose)();
					operate_flag=1;
          break;
          case EC11_RIGHT_FAST: ec11_int_event1=EC11_IDLE; 
          (*EcllRightFastRespose)();
					operate_flag=1;
          break;
      }
			return operate_flag;
}
 
void Ec11ResposeNothing(void){//业务逻辑

}
void EcllLeftSlow(void){//业务逻辑
     
	   if(system_data.InTempSetBackup<=350){system_data.InTempSetBackup=system_data.InTempSetBackup-5;}
		 else {system_data.InTempSetBackup=system_data.InTempSetBackup-10;}

	   if(system_data.InTempSetBackup<InTempSetMin){system_data.InTempSetBackup=InTempSetMin;}
}
void EcllRightSlow(void){//业务逻辑
	   if(system_data.InTempSetBackup>=350){system_data.InTempSetBackup=system_data.InTempSetBackup+10;}
		 else {system_data.InTempSetBackup=system_data.InTempSetBackup+5;}
	   
	   if(system_data.InTempSetBackup>InTempSetMax){system_data.InTempSetBackup=InTempSetMax;}
}	
void EcllButtonShortPress(void){//业务逻辑
		 if(work_process==rtd_temp_set)
		 {
		     work_process=work_process_backups;
			   system_data.InTempSet=system_data.InTempSetBackup;
		 }
		 else 
		 {
		 		 work_process_backups=work_process;
		     work_process=rtd_temp_set;
			   system_data.InTempSetBackup=system_data.InTempSet;			 
		 }
		 BuzzOn();

}

void EcllButtonLongPress(void){//业务逻辑

}
void EcllLeftFast(void){//业务逻辑
//	   system_data.InTempSetBackup=system_data.InTempSetBackup-25;
//	   if(system_data.InTempSetBackup<InTempSetMin){system_data.InTempSetBackup=InTempSetMin;}
}
void EcllRightFast(void){//业务逻辑
//	   system_data.InTempSetBackup=system_data.InTempSetBackup+25;
//	   if(system_data.InTempSetBackup>InTempSetMax){system_data.InTempSetBackup=InTempSetMax;}
}

