/***************************用于定义各种接口******************************/
#ifndef		__thermocouple_h__
#define		__thermocouple_h__
#include "config.h"
#define 	TempMin      -20
#define 	TempMAX      800
#define   AdCntMax     1

#define   TempFailMax	 96	//202℉(96℃)		
#define Timer120s  		 120
#define Timer90s  		 90

#define BuzzOnTime     330//unit:1ms
#define BuzzOffTime    330//unit:1ms
#define Halt30s        30

#define StandbyTime 	 20 //无操作10秒进入休眠时间,unit:500ms
//0℃AD:293
//500℃AD:1803
#define TCA_DEF        168   
#define TCB_DEF        1803


#define AdValMax       4000

#define  Thermocouple1Temp_ADC 1              
#define  Thermocouple2Temp_ADC 2  


#define ThermocoupleTempErr    960
typedef struct
{
   volatile u16 A;
   volatile u16 B;	 			
}TC_Parm;

typedef struct
{
	int16	Thermocouple1;		
	int16	Thermocouple2;		
}Thermocouple_GetTypeDef;


Thermocouple_GetTypeDef ThermocoupleTempGet_Task(void);

#endif

