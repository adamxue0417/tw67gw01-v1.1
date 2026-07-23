#ifndef		__BATTERY_LEVEL_H__
#define		__BATTERY_LEVEL_H__
#include "config.h"
#define battery_num      4
void BatteryInit(void);
u8 BatteryLevelGet(void);
extern u32 TypeC_adc_value;
extern u16 Battery_Percentage;
void Power_Switch(void);
#endif

