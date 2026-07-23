#ifndef		__CONFIG_H__
#define		__CONFIG_H__
/***************************单片机的头文件******************************/
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
//#include "main.h"
/******************数据类型定义********************************/
//typedef unsigned char	u8;
//typedef signed char		int8;
//typedef unsigned int	u16;
//typedef signed int		int16;
//typedef unsigned long 	u32;
//typedef signed long 	int32;
#include "ht32.h"
#include "adc.h"
#include "UART1.h"
#include "UART2.h"
#include "UART3.h"
//#include "SCTM2.h"
//#include "SCTM3.h"
//#include "test.h"
#include "stdint.h"
//#include "lcd_tm1640.h"
#include "PID.h"
#include "ec11.h"
#include "stdio.h"
#include "led.h"
//#include "tim.h"
#include "buzz.h"
#include "hx711.h"
//#include "bh66f5242.h"
//#include "key_tm6108.h"
#include "fan.h"
#include "mot_bdc.h"
#include "ignitor_pulse.h"
#include "solenoid_valve.h"
#include "start_up.h"
#include "rtd_temp_control.h"
//#include "rtd_temp_set.h"
//#include "shutdown.h"
//#include "warning.h"
#include "main_control.h"
#include "PID.h"
//#include "battery_level.h"
//#include "esp32.h"
#include "delay.h"
#include "TaskScheduler.h"
#include "adjust_valve.h"
//#include "usart.h"
//#include "ht32.h"
//#include "GPIO.h"
//#include "config.h"
//#include "BFTM0.h"
//#include "ADC.h"
#include "USART1.h"
#include "UART0.h"
//#include "UART3.h"
//#include "I2C1.h"
//#include "SCTM1.h"
//#include "SCTM2.h"
//#include "SCTM3.h"
//#include "GPTM0.h"
//#include "MCTM0.h"
//#include "EXTI.h"
#include "FSD.h"
#include "ht32.h"
#include "GPIO.h"
#include "BFTM0.h"
#include "EXTI.h"
#include "ADC.h"
#include "UART1.h"
#include "UART2.h"
#include "UART3.h"
#include "USART0.h"
//#include "USART1.h"
#include "SCTM3.h"
#include "GPTM0.h"
#include "MCTM0.h"
//#include "SCTM1.h"
#include "SCTM2.h"

//系统参数的定义
#define version                    "100"
#define ShutdownTime                30*60    //30min
#define InTempSetMin                500
#define InTempSetMax                950
#define WarningTemp_ErH             1290
#define UnitF                       0
#define UnitC                       1
#define fan_speed_percent           5  //0~10值  代表0% ~ 100%
#define mot_speed_percent           4  //0~10值  代表0% ~ 100%
#define mot_dir_cw                  1  //0 反转   1正转
#define adjust_mot_speed_percent    70  //0~100值  代表0% ~ 100%
#define adjust_mot_speed_max    	100  //0~10值  代表0% ~ 100%
#define adjust_mot_dir_cw           1  //0 反转   1正转
#define adjust_mot_dir_ccw          0  //0 反转   1正转
#define IGNITOR_CONTROL_PERCENT     8
#define VALVE_CONTROL_PERCENT       8
#define ThermocoupleWarningValue    120
#define InTemp_channel              0
#define Thermocouple1_channel       1
#define Thermocouple2_channel       2
#define Percent60       			60
#define Percent80       			80
#define Percent90       			90
#define Percent0       				0
//#define adjust_valve_position_max   163

#define adjust_valve_position_max   5350
#define adjust_valve_position_min   0
#define pid_run_cycle               15000    //7s

#define TemperatureF 1
#define TemperatureC 0
#define  TempErr 1999             //计算出错，返回这个数字，probeset华氏度会包含一位小数，扩大10倍
#define  TempErH 615             //补偿后的温度太高
#define  TempNop 960


#define Control_ON 1
#define Control_OFF 0
//运行指示灯接口定义
//#define led_toggle;        			  {HT_GPIOC->DOUTR ^= GPIO_PIN_13;}


//#define     Power_en(a);	     {GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_1,   a );}
#define     Power_en(a);	     {GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_1,  a );}
//#define     Power_en(a);	     GPIO_SetOutBits(HT_GPIOC, GPIO_PIN_13); //{GPIO_WriteOutBits(HT_GPIOC, GPIO_PIN_13,  a );}

#define 	IPOWER_EN_LOW();  	{GPIO_ClearOutBits       (OUT_PC13_GPIO_PORT, OUT_PC13_GPIO_PIN);\
														 GPIO_DirectionConfig    (OUT_PC13_GPIO_PORT, OUT_PC13_GPIO_PIN, GPIO_DIR_OUT);}//OUTPUT

//蜂鸣器接口定义
#define buzz_on          				  GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_10,1)  
#define buzz_off         				  GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_10,0)  
														 
//POWER
#define power_key                        GPIO_ReadInBit(HT_GPIOB, GPIO_PIN_12)
#define Power_on                  GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_1,1)
//TFT														 
#define tft_on                           GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_14,1)  														 
#define tft_off                          GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_14,0)	
		
//FAN
#define Fan_State                 GPIO_ReadInBit(HT_GPIOA, GPIO_PIN_11)
#define	Fan_DIR_H                 GPIO_WriteOutBits(HT_GPIOC, GPIO_PIN_10,1)
#define	Fan_DIR_L                 GPIO_WriteOutBits(HT_GPIOC, GPIO_PIN_10,0)
#define	Fan_En                    GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_11,1)
#define	Fan_Disen                   GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_11,0)
														 
////点火接口定义  
#define ignitor_states						GPIO_ReadInBit(HT_GPIOA, GPIO_PIN_7)
#define ignitor_h        					GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_9,1)
#define ignitor_l        					GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_9,0)
#define ignitor_on       					1
#define ignitor_off      					0

////电磁阀控制接口定义  ...
//#define VCCA_EN_MCU1_H            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6,GPIO_PIN_SET)
//#define VCCA_EN_MCU1_L            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6,GPIO_PIN_RESET)
//#define VALVE_CONTROL_GPIO_H      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_SET)
//#define VALVE_CONTROL_GPIO_L      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_RESET)
//#define VALVE_CONTROL_GPIO2_H      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4,GPIO_PIN_SET)
//#define VALVE_CONTROL_GPIO2_L      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4,GPIO_PIN_RESET)


//#define H_Flag   HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7)
//#define L_Flag   HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7)


//#define Valve_Start_FB HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13)



//#define MCU2_FB HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2)
//电磁阀控制接口定义  ...
#define Hall_Out                  GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_5)
#define adjust_valve_control1_h   GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_10,1)
#define adjust_valve_control1_l   GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_10,0)

//#define adjust_valve_control2_h   GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_11,1)//xx
//#define adjust_valve_control2_l   GPIO_WriteOutBits(HT_GPIOA, GPIO_PIN_11,0)//xx

#define adjust_valve_max_flag     GPIO_ReadInBit(HT_GPIOD, GPIO_PIN_0)//xx

#define adjust_valve_min_flag     GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_8)//xx

//#define  Power_Switch_en			  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_SET)	//如果接入适配器 en 否则disen
//#define  Power_Switch_disen			  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, GPIO_PIN_RESET)	
#define MCU2_FB                    GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_9)
//火焰感应离子针
//#define flame_detect      				GPIO_ReadInBit(GPIOA, GPIO_PIN_12)
//#define flame_detect2      				HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_12)

//FSD
//#define FSD_MCU1_H   GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_6,1)
//#define FSD_MCU1_L   GPIO_WriteOutBits(HT_GPIOB, GPIO_PIN_6,0)

//EC11旋钮接口定义
#define Ec11A01           				  GPIO_ReadInBit(HT_GPIOD, GPIO_PIN_3)
#define Ec11B01           				  GPIO_ReadInBit(HT_GPIOD, GPIO_PIN_1)
#define Ec11Button1      				  GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_3)
#define Ec11A02           				  GPIO_ReadInBit(HT_GPIOA, GPIO_PIN_14)
#define Ec11B02           				  GPIO_ReadInBit(HT_GPIOA, GPIO_PIN_15)
#define Ec11Button2      				  GPIO_ReadInBit(HT_GPIOC, GPIO_PIN_2)

typedef enum 
{
	idle,	
	test,
  start_up,
	rtd_temp_control,
	rtd_temp_set,
	shutdown,
	warning
}_work_process;
extern _work_process work_process,work_process_backups;

typedef enum _WorkState
{
  WorkIdle=0,
  WorkStartUp,
  WorkFeed,
  WorkRun,
  WorkShutDown,
  WorkErr,
  WorkErHInit,
  WorkSleep,
  WorkIap,
  WorkWating,
  ReSet,
  WorkSelfCheck,
}WorkState;		
extern WorkState SystemWorkState;

typedef struct 
{
  u8 temperature_uints;
  int	InTempSet;
  int	InTempSetBackup;	
  u8 fan_run_state;
  u8 mot_run_state;
  u8 prime_run_state;	
	u8  valve_run_state;
	u8 fan_pwm_duty;  
  u8 mot_pwm1_duty;
  u8 mot_pwm2_duty;	
  u8 adjust_valve_pwm1_duty;
  u8 adjust_valve_pwm2_duty;		
	u32 fan_frequency;
	u32 mot_frequency;
  u16 HotXSYSCounter;	
  u16 FeedXSYSCounter;	
	u8  IgnitorSucessFlag;
	u16 TimerMinutesAct;
	u16 TimerSecondsAct;
	u8 TimerHourSet;
	u8 TimerMinuteSet;
  u8 TimerSecondsSet;	
	u8  MotSpeedSet;	
	u8  MenuSet;
	u8  SetIndex;  
	u8  turntable_en;
	u32 adjust_valve_position_value;
	u8  adjust_valve_run_state;
	u16 adjust_valve_position_set;
	
}_system_data;   
extern _system_data system_data;

typedef struct
{
	u16	Proble1;		
	u16	Proble2;		
	u16	Proble3;	
	u16	ProbleC;		
	u16	InTempair;
	u16 InTempstone;
	u16 InTempfsd;	
	u16 InTempSetValue;
	u16 Probe1SetValue;
	u16 Probe2SetValue;
	u16 Probe3SetValue;
	u16 ProbeCSetValue;
	u16 InTempSetMaxValue;
	u16 InTempSetMinValue;
	u16 ProbeSetMaxValue;
	u16 ProbeSetMinValue;
	u8 Probe1ReachSetTemp;
	u8 Probe2ReachSetTemp;
	u8 Probe3ReachSetTemp;
	u8 ProbeCReachSetTemp;	
	u8 ProbeCSetTempDone;
	u8 TemperatureUnits;
	u8 Pset;
	u16	InTtempDis;	
	u16	InTtempCalDis;	
	u16	InTtempSaveHigh;	
	u8	TempSetSwitch;
	u16 InTempSetValueSave;
	u16 InTempSetValueEdit;
	u16 Battery;
	u16 BatDetect;	
	u16 BoardTemp;	
	u16 ProbleCount1;	
	u16 ProbleCount2;		
	u16 InTimeSetValueEdit;	
	u16 InTimeSetValue;	
	u16 InTtempp;
	u16 BatteryCal;
  u16 InTtempcompare;	
} Temp_GetTypeDef;
extern  Temp_GetTypeDef Temperature;
//Temp_GetTypeDef Temperature;
Temp_GetTypeDef Temp_Get(void) ;
void WorkDisplay(_work_process work_process_display,Temp_GetTypeDef temp,u8 clear) ;
#endif

////系统参数的定义
//#define version                    "100"
//#define ShutdownTime                30*60    //30min
//#define InTempSetMin                500
//#define InTempSetMax                1200
//#define WarningTemp_ErH             1290
//#define UnitF                       0
//#define UnitC                       1
//#define fan_speed_percent           5  //0~10值  代表0% ~ 100%
//#define mot_speed_percent           4  //0~10值  代表0% ~ 100%
//#define mot_dir_cw                  1  //0 反转   1正转
//#define adjust_mot_speed_percent    9  //0~100值  代表0% ~ 100%

//#define adjust_mot_speed_percent2   6  //0~100值  代表0% ~ 100%
//#define adjust_mot_dir_cw           1  //0 反转   1正转
//#define adjust_mot_dir_ccw          0  //0 反转   1正转
//#define IGNITOR_CONTROL_PERCENT     10
//#define VALVE_CONTROL_PERCENT       8
//#define ThermocoupleWarningValue    110
//#define InTemp_channel              0
//#define Thermocouple1_channel       1
//#define Thermocouple2_channel       2

//#define adjust_valve_position_max   5350
//#define adjust_valve_position_min   0
//#define pid_run_cycle               15000    //7s
////运行指示灯接口定义
////#define led_toggle        			  HAL_GPIO_TogglePin(GPIOB, GPIO_PIN_15)
////蜂鸣器接口定义
//#define buzz_on          				  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_SET)  
//#define buzz_off         				  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13,GPIO_PIN_RESET)  

//#define Buzzer_ON  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET)
//#define Buzzer_OFF  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET)



////离子针接口定义
//#define FireState1 HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5)
//#define FireState2 HAL_GPIO_ReadPin(GPIOC, GPIO_PIN_15)



////点火接口定义
//#define ignitor_h        					HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_SET)
//#define ignitor_l        					HAL_GPIO_WritePin(GPIOB, GPIO_PIN_14,GPIO_PIN_RESET)
//#define ignitor_States						HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_14)
//#define ignitor_on       					1
//#define ignitor_off      					0

////电磁阀控制接口定义  ...
//#define VCCA_EN_MCU1_H            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6,GPIO_PIN_SET)
//#define VCCA_EN_MCU1_L            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6,GPIO_PIN_RESET)
//#define VALVE_CONTROL_GPIO_H      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_SET)
//#define VALVE_CONTROL_GPIO_L      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12,GPIO_PIN_RESET)
//#define VALVE_CONTROL_GPIO2_H      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4,GPIO_PIN_SET)
//#define VALVE_CONTROL_GPIO2_L      HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4,GPIO_PIN_RESET)


//#define H_Flag   HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7)
//#define L_Flag   HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7)




//#define adjust_valve_control1_h   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_SET)
//#define adjust_valve_control1_l   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5,GPIO_PIN_RESET)

//#define adjust_valve_control2_h   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_SET)
//#define adjust_valve_control2_l   HAL_GPIO_WritePin(GPIOB, GPIO_PIN_8,GPIO_PIN_RESET)

//#define adjust_valve_min_flag     HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_7)
//#define adjust_valve_max_flag     HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_11)

//#define Valve_Start_FB HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_13)



//#define MCU2_FB HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_2)


////wifi
//#define		WIFI_Power_ON HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_SET)
//#define		WIFI_Power_OFF HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, GPIO_PIN_RESET)
////RS485
//#define		RS485_Power_ON HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET)
//#define		RS485_Power_OFF HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET)	
////编码器接口定义
//#define Encoder_ON	1
//#define Encoder_OFF	0
//#define Ec11A 				HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4)

//#define Ec11B 				HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_3)

//#define KEY_BUT			    HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5)


////称重接口定义
////#define DOUT_HX711_H              HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11,GPIO_PIN_SET)
////#define DOUT_HX711_L    					HAL_GPIO_WritePin(GPIOA, GPIO_PIN_11,GPIO_PIN_RESET)
////#define DOUT_HX711      					HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_11)
////#define SCK_HX711_H     					HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12,GPIO_PIN_SET)
////#define SCK_HX711_L     					HAL_GPIO_WritePin(GPIOA, GPIO_PIN_12,GPIO_PIN_RESET)


//typedef enum 
//{
//	idle,	
//	test,
//  start_up,
//	rtd_temp_control,
//	rtd_temp_set,
//	shutdown,
//	warning,
//	Start
//}_work_process;
//extern _work_process work_process,work_process_backups;


//typedef struct 
//{
//  u8 temperature_uints;
//  int	InTempSet;
//  int	InTempSetBackup;	
//  u8 fan_run_state;
//  u8 mot_run_state;
//  u8 prime_run_state;	
//	u8  valve_run_state;
//	u8 fan_pwm_duty;  
//  u8 mot_pwm1_duty;
//  u8 mot_pwm2_duty;	
//  u8 adjust_valve_pwm1_duty;
//  u8 adjust_valve_pwm2_duty;		
//	u32 fan_frequency;
//	u32 mot_frequency;
//  u16 HotXSYSCounter;	
//  u16 FeedXSYSCounter;	
//	u8  IgnitorSucessFlag;
//	u16 TimerMinutesAct;
//	int8 TimerHourSet;
//	int8 TimerMinuteSet;	
//	int8  MotSpeedSet;	
//	int8  MenuSet;
//	u8  SetIndex;  
//	u8  turntable_en;
//	u16 adjust_valve_position_value;
//	u8  adjust_valve_run_state;
//	u16 adjust_valve_position_set;
//	
//}_system_data;   
//extern _system_data system_data;


//void WorkDisplay(_work_process work_process_display,Temp_GetTypeDef temp,u8 clear,uint8_t battery_level) ;
//#endif


