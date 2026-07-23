/***************************用于定义各种接口******************************/
#ifndef		__START_UP_H__
#define		__START_UP_H__
#include "config.h"

//void StartUpControl(Temp_GetTypeDef Temperature);
extern u8 ignitor_success_flag;
void StartUpTimeFillIrq(void);
extern u16 ResetCount1;
extern u16 LowTempCount;
void StartUpControlValve(void);
void PID_Control(void);
extern u16 PreHeatCount;
extern u8 ResetErrCount;
extern u8  ResetFlag1;
void Adjust_Valve_Work(u16 Size);
extern u8 IgnitorWorkFlag;
void Adjust_valve_runandstop(void);
#endif
