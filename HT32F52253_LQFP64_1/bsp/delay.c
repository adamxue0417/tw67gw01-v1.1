#include "config.h"

#include "delay.h"
#include "ht32.h"

/* 全局变量定义 */
volatile uint32_t g_uiMillisecondCounter = 0;
volatile TimerTaskFlags_t g_tTimerTasks = {0};

/* 内部变量 */
static uint32_t s_ui10msCounter = 0;
static uint32_t s_ui100msCounter = 0;
static uint32_t s_ui1000msCounter = 0;

static u8  fac_us=0;//us延时倍乘数

//初始化延迟函数
void delay_init()	 
{
	SYSTICK_ClockSourceConfig(SYSTICK_SRC_STCLK);	//选择外部时钟  HCLK/8=6M
	fac_us=SystemCoreClock/8000000;	//为系统时钟的1/8  
}								    

//延时nus
//nus为要延时的us数.		    								   
void delay_us(u32 nus)
{		
	u32 temp;	    	 
	SysTick->LOAD=nus*fac_us; //时间加载	  		 
	SysTick->VAL=0x00;        //清空计数器
	SysTick->CTRL|=SysTick_CTRL_ENABLE_Msk ;          //开始倒数	 
	do
	{
		temp=SysTick->CTRL;
	}
	while(temp&0x01&&!(temp&(1<<16)));//等待时间到达   
	SysTick->CTRL&=~SysTick_CTRL_ENABLE_Msk;       //关闭计数器
	SysTick->VAL =0X00;       //清空计数器	 
}


//延时nms
void delay_ms(u16 nms)
{	 		 
		while(nms--)
	    delay_us(1000);
} 

void User_1ms_Callback(void)
{
	SCH_Update();
    

}

/**
  * @brief  1ms定时器中断处理函数
  */
void TIMER_1ms_IRQHandler(void)
{
    /* 1ms计数器递增 */
    g_uiMillisecondCounter++;
    
    /* 设置1ms任务标志 */
    g_tTimerTasks.bTask1ms = 1;
    
    /* 10ms任务处理 */
    s_ui10msCounter++;
    if (s_ui10msCounter >= 10)
    {
        s_ui10msCounter = 0;
        g_tTimerTasks.bTask10ms = 1;
        
        /* 100ms任务处理 */
        s_ui100msCounter++;
        if (s_ui100msCounter >= 10)
        {
            s_ui100msCounter = 0;
            g_tTimerTasks.bTask100ms = 1;
            
            /* 1000ms任务处理 */
            s_ui1000msCounter++;
            if (s_ui1000msCounter >= 10)
            {
                s_ui1000msCounter = 0;
                g_tTimerTasks.bTask1000ms = 1;
            }
        }
    }
    
    /* 自定义的1ms处理函数 */
    User_1ms_Callback();
}

/**
  * @brief  获取系统运行时间（毫秒）
  */
uint32_t TIMER_GetMilliseconds(void)
{
    return g_uiMillisecondCounter;
}

/**
  * @brief  延时指定毫秒数
  */
void TIMER_DelayMs(uint32_t uiDelayMs)
{
    uint32_t uiStartTime = g_uiMillisecondCounter;
    
    /* 等待指定时间过去 */
    while ((g_uiMillisecondCounter - uiStartTime) < uiDelayMs)
    {
        /* 可以在这里添加空闲任务或低功耗模式 */
        // __WFI(); /* 等待中断，进入低功耗 */
    }
}

/**
  * @brief  检查是否到达指定时间
  */
uint8_t TIMER_IsTimeElapsed(uint32_t uiStartTime, uint32_t uiDuration)
{
    /* 处理计数器溢出情况 */
    if (g_uiMillisecondCounter >= uiStartTime)
    {
        return ((g_uiMillisecondCounter - uiStartTime) >= uiDuration);
    }
    else
    {
        /* 计数器溢出后的处理 */
        return ((0xFFFFFFFF - uiStartTime + g_uiMillisecondCounter + 1) >= uiDuration);
    }
}

/**
  * @brief  初始化定时器处理模块
  */
TIMER_HANDLER_Status TIMER_Handler_Init(void)
{
    /* 重置所有计数器 */
    g_uiMillisecondCounter = 0;
    s_ui10msCounter = 0;
    s_ui100msCounter = 0;
    s_ui1000msCounter = 0;
    
    /* 清除所有任务标志 */
    g_tTimerTasks.bTask1ms = 0;
    g_tTimerTasks.bTask10ms = 0;
    g_tTimerTasks.bTask100ms = 0;
    g_tTimerTasks.bTask1000ms = 0;
    
    return TIMER_HANDLER_OK;
}
///**
// * @brief 微秒延时
// * @param  {*} 微秒延时数
// * @return {*} none
// */
//void delay_1us(uint32_t us)
//{
//			__IO uint32_t currentTicks = SysTick->VAL;
//			/* Number of ticks per millisecond */
//			const uint32_t tickPerMs = SysTick->LOAD + 1;
//			/* Number of ticks to count */
//			const uint32_t nbTicks = ((us - ((us > 0) ? 1 : 0)) * tickPerMs) / 1000;
//			/* Number of elapsed ticks */
//			uint32_t elapsedTicks = 0;
//			__IO uint32_t oldTicks = currentTicks;
//			do {
//						currentTicks = SysTick->VAL;
//						elapsedTicks += (oldTicks < currentTicks) ? tickPerMs + oldTicks - currentTicks :
//														oldTicks - currentTicks;
//						oldTicks = currentTicks;
//				 } while (nbTicks > elapsedTicks);
//}

