#ifndef __DATESAVE_H
#define __DATESAVE_H 
#include "config.h"
#define CMD_IDLE    0		 //空闲模式
#define CMD_READ    1		 //IAP字节读命令
#define CMD_PROGRAM 2		 //IAP字节编程命令
#define CMD_ERASE   3		 //IAP字节擦除命令
#define ENABLE_IAP  0X82     //if SYSCLK<20MHz
#define IAP_ADDRESS 0X0400	 //测试地址 
#define DateNumMax 512
extern u8 UpdateDateBuffer[DateNumMax];//
void DateSaveInit(void);
void DateSaveTask(void);
#endif



