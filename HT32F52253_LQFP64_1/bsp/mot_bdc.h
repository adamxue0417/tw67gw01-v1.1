#ifndef __MOT_BDC_H__
#define __MOT_BDC_H__
#include "config.h"

#define Clockwise 1
#define Nticlockwise 0


void mot_stop(void);
void mot_pwm1_control(u8 pwm_duty);
void mot_pwm2_control(u8 pwm_duty);
void mot_control(u8 pwm_duty,u8 dir);
void Feed_XS_YS(u16 x, u16 y);
void mot_speed_calculate(void);
void mot_speed_feedback(void);
void FeedXSYSCounterIrq(void);
void turntable_control(u8 en);
void MOT_Run(u8 Run_mode, u8 direction, u8 Run_level);
#endif
