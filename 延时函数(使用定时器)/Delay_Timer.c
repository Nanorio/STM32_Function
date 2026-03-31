/*
	使用通用定时器或基本定时器延时毫秒ms级别的延时函数，TIM2~TIM5,TIM6~TIM7
*/

#include "stm32f10x.h"                  // Device header

/**
  * 函    数：定时器TIM4初始化
  * 参    数：无
  * 返 回 值：无
  */
void Delay_Timer_Init(void)
{
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);			//开启TIM4的时钟
	
	/*配置时钟源*/
	TIM_InternalClockConfig(TIM4);		//选择TIM4为内部时钟，若不调用此函数，TIM默认也为内部时钟
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;		//时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up;	//计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 1000 - 1;				//计数周期，即ARR的值
	TIM_TimeBaseInitStructure.TIM_Prescaler = 72 - 1;				//预分频器，即PSC的值
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;			//重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM4, &TIM_TimeBaseInitStructure);				//将结构体变量交给TIM_TimeBaseInit，配置TIM4的时基单元	
// ⭐计时频率：72MHz/1000/720=1000Hz	,也就是最小定时周期为1ms，后面套一层for循环可以实现n毫秒延时

}


/*毫秒ms级别延时函数*/
void Delay_Timer(uint16_t ms){
	TIM_Cmd(TIM4, ENABLE);
	for (uint16_t i = 0 ; i < ms ; i++){
		TIM_SetCounter(TIM4,0);
		while(TIM_GetFlagStatus(TIM4, TIM_FLAG_Update) == RESET);    // 等待定时器标志位(等待1ms到来)
		TIM_ClearFlag(TIM4, TIM_FLAG_Update);        // 清除溢出标志
	}
	TIM_Cmd(TIM4,DISABLE);
}
