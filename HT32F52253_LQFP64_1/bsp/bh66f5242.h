/***************************用于定义各种接口******************************/
#ifndef		__BH66F5242_H__
#define		__BH66F5242_H__
#include "config.h"
//#define  HaveTempErr    1
//#define  NoTempErr      0
#define USR_ADC_COUNT	  10
#define USR_ADC_CH_NR	  6
//#define TempErr         9999
//extern u8 TempUnplugeErr[11];
//typedef struct
//{			
//	int	InTemp;	
//	int InTtempCalDis;
//	int Thermocouple1;
//	int Thermocouple2;	
//	u16  IntTempOriginal;	
//} Temp_GetTypeDef;

//extern Temp_GetTypeDef Temperature;
typedef struct channel_evn_s {
	u16 max;
	u16 min;
	u16 vol;
	u32 sum;
} channel_env_t;
extern channel_env_t ch_env[USR_ADC_CH_NR];
//extern u8 ADC_Start_DMA_OVER;
//void TempGet_Init(void);
//void adc_config(void);
//void Get_Filter_ADC12bitResult(void);
//void TempInit(void);
//void TempStabDis(void);
//Temp_GetTypeDef ThermocoupleTempGet_Task(void);
//void  LCDDisplayCalculation(Temp_GetTypeDef* Temperature);
//u32 adc_filter(u8 channel);
#endif
