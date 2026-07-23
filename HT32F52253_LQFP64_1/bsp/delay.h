 #ifndef __DELAY_H
#define __DELAY_H 			   
#include "ht32.h"


/* 函数返回状态定义 */
typedef enum {
    TIMER_HANDLER_OK      = 0,    /* 操作成功 */
    TIMER_HANDLER_ERROR   = -1,   /* 操作失败 */
    TIMER_HANDLER_BUSY    = -2    /* 处理繁忙 */
} TIMER_HANDLER_Status;

/* 1ms计数器，可用于时间基准 */
extern volatile uint32_t g_uiMillisecondCounter;

/* 任务标志位结构 */
typedef struct {
    uint32_t bTask1ms    : 1;     /* 1ms任务标志 */
    uint32_t bTask10ms   : 1;     /* 10ms任务标志 */
    uint32_t bTask100ms  : 1;     /* 100ms任务标志 */
    uint32_t bTask1000ms : 1;     /* 1000ms任务标志 */
    uint32_t reserved    : 28;    /* 保留位 */
} TimerTaskFlags_t;

extern volatile TimerTaskFlags_t g_tTimerTasks;

/**
  * @brief  1ms定时器中断处理函数
  * @note   此函数应在1ms定时器中断服务程序中被调用
  * @retval None
  */
void TIMER_1ms_IRQHandler(void);

/**
  * @brief  获取系统运行时间（毫秒）
  * @retval 系统运行时间（毫秒）
  */
uint32_t TIMER_GetMilliseconds(void);

/**
  * @brief  延时指定毫秒数（非阻塞式，基于1ms中断）
  * @param  uiDelayMs: 要延时的毫秒数
  * @retval None
  */
void TIMER_DelayMs(uint32_t uiDelayMs);

/**
  * @brief  检查是否到达指定时间
  * @param  uiStartTime: 开始时间（毫秒）
  * @param  uiDuration: 持续时间（毫秒）
  * @retval 1: 时间到达, 0: 时间未到达
  */
uint8_t TIMER_IsTimeElapsed(uint32_t uiStartTime, uint32_t uiDuration);
void delay_init(void);
void delay_ms(u16 nms);
void delay_us(u32 nus);

#endif









