#ifndef		__EC11_H__
#define		__EC11_H__
#include "config.h"
#define Encoder_ON	1
#define Encoder_OFF	0
typedef enum EC11_STATE {	//EC11编码器状态
	EC11_IDLE = 0,					//空闲态
	EC11_LEFT,					//逆时针慢转
	EC11_RIGHT,					//顺时钟慢转
	EC11_BUT,					//短按
	EC11_BUT_LONG,					// 3s长按
	EC11_LEFT_FAST,					// 逆时针快转
	EC11_RIGHT_FAST,				// 顺时针快转
} EC11_STA;
extern EC11_STA ec11_int_event1,ec11_int_event2;

void EC11_EXTI_Init(void);
void EC11_KEY_Scan(void);
void ecllEncoderTask(void);
void ExtInit(void);
void EC11_Clear(void);
void ec11MessageOutput(void);
void Ec11EncoderScan(void);
void ec11MessageOutput2(void);
u8 Ec11Respose1(void(*ecllLeftSlowRespose)(),void(*ecllRightSlowRespose)(),void(*ecllButtonShortRespose)(),void(*ecllButtonLongRespose)(),
	               void(*ecllLeftFastRespose)(),void(*ecllRightFastRespose)());
u8 Ec11Respose2(void(*ecllLeftSlowRespose)(),void(*ecllRightSlowRespose)(),void(*ecllButtonShortRespose)(),void(*ecllButtonLongRespose)(),
	               void(*ecllLeftFastRespose)(),void(*ecllRightFastRespose)());
void Ec11ResposeNothing(void);//业务逻辑
void EcllLeftSlow(void);//业务逻辑
void EcllRightSlow(void);//业务逻辑
void EcllButtonShortPress(void);//业务逻辑
void EcllButtonLongPress(void);//业务逻辑
void EcllLeftFast(void);//业务逻辑
void EcllRightFast(void);//业务逻辑
#endif
