#ifndef __FAN_H__
#define __FAN_H__
#include "config.h"
void fan_pwm_control(u8 pwm_duty);
void fan_stop(void);
void fan_control(u8 pwm_duty);//0~10;
void fan_high_speed_on(void);
void fan_low_speed_on(void);
void fan_speed_feedback(void);
void fan_speed_calculate(void);
#endif
