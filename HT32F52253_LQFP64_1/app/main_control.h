/***************************用于定义各种接口******************************/
#ifndef		__MAIN_CONTROL_H__
#define		__MAIN_CONTROL_H__
#include "config.h"
void MainControl(void);
void SysDataInit(void);
void TempTask(void);

extern u8 ErrCode;

extern u8 BeepOnFlag;

extern u8 batterylevel;

#define StartUp       0
#define Run           1
#define Stop           2
#define Sleep         3
#define Err 	        4
#define Iap           5
#define ModeReSet     6
#define Shutdown     7
#define StartUpInit  8
#define Waiting         9
#define SelfCheck  10


#endif
