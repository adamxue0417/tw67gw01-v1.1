#ifndef __ADJUST_VALVE_H__
#define __ADJUST_VALVE_H__
#include "config.h"
void adjust_valve_pwm1_control(u8 pwm_duty);
void adjust_valve_pwm2_control(u8 pwm_duty);
void adjust_valve_stop(void);
void adjust_valve_control(u8 pwm_duty,u8 dir,u16 set_position);
void adjust_valve_open_value(uint16_t value);//0~270
void adjust_valve_feedback_detect(void);
void adjust_valve_cw(u8 pwm_duty);
void adjust_valve_init(void);
extern u8 Adjust_valve_Init_flag;
void Adjust_Valve_Detect(void);
u16 Adjust_Valve_Val(u8 channel);
extern u8 AdjustValveRunFlag;
extern volatile u8 AdjustValveDriveCommand;
extern volatile u8 AdjustValveDriveDuty;
extern volatile u8 AdjustValveMinLimitLevel;
extern volatile u8 AdjustValveMaxLimitLevel;
extern volatile u8 AdjustValveLimitCycleEnabled;
extern volatile u8 AdjustValveLimitCycleDirection;
extern volatile u32 AdjustValveLimitCycleReversalCount;
extern volatile u16 AdjustValveHallPulsePosition;
extern volatile u16 AdjustValveCalibratedPulseMax;
extern volatile u16 AdjustValveCalibrationPulseCount;
extern volatile u8 AdjustValvePositionCalibrated;
extern volatile u16 AdjustValvePidOutput;
extern volatile u16 AdjustValvePidTargetPulse;
extern volatile u16 AdjustValveStartupPulseCount;
extern volatile u8 AdjustValvePeriodicCalibrationActive;
extern volatile u32 AdjustValvePeriodicCalibrationElapsedMs;
extern volatile u32 AdjustValvePeriodicCalibrationCount;
extern u16 counttime;
void adjust_valve_ccw(u8 pwm_duty);
void Adjust_Valve_Close(void);
void AdjustValveLimitCycleTask(void);
#endif


