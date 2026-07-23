#ifndef __SOLENOID_VALVE_H__
#define __SOLENOID_VALVE_H__
#include "config.h"
#define power_on    1
#define power_off   0
#define com_on      1
#define com_off     0
extern u8  VALVE2_CONTROL ;
extern u8 VALVE_CONTROL_EN;
extern u8  MAIN_L_MCU1_EN ; 
extern u8 FlameOnFlag;
void valve_control(uint8_t power_control);
void valve_pwm_control(u8 en);
void mcu2_valve_on(void);
void mcu2_valve_off(void);
void AdjustReset(void);
extern u16 Valve_Time;
void valve_Err_Detect(void);
void valve_pwm_control_power_en(u8 pwm_duty,u8 en);
void Valve_Task(void);
#endif
