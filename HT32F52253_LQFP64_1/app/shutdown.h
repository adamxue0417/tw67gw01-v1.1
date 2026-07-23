/***************************用于定义各种接口******************************/
#ifndef		__SHUTDOWN_H__
#define		__SHUTDOWN_H__
#include "config.h"

void shutdown_control(Temp_GetTypeDef Temperature);
void ShutdownTimeFillIrq(void);

#endif
