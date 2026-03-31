/*
	使用某个时钟来产生PWM波形，并通过中断控制发送的脉冲数量，可设置占空比
*/

#include "stm32f10x.h"                  // Device header
//#include <USART1.h>

/**
  * 函    数：PWM初始化,用的是通用计数器TIM2~5,注意你的开发板是否有这些定时器
  * 参    数：无
  * 返 回 值：无
  */
void PWM_Init(void)
{
	/*开启时钟*/
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE);			//开启TIM3的时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);			//开启GPIOB的时钟
	
	/*GPIO初始化*/
	GPIO_InitTypeDef GPIO_InitStructure;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(GPIOB, &GPIO_InitStructure);							//将PB0引脚初始化为复用推挽输出，B0固定是TIM3的3号通道	
																	//受外设控制的引脚，均需要配置为复用模式
	GPIO_ResetBits(GPIOB,GPIO_Pin_0);
	
	/*配置时钟源*/
	TIM_InternalClockConfig(TIM3);		//选择TIM3为内部时钟，若不调用此函数，TIM默认也为内部时钟
	
	/*时基单元初始化*/
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStructure;				//定义结构体变量
	TIM_TimeBaseInitStructure.TIM_ClockDivision = TIM_CKD_DIV1;     //时钟分频，选择不分频，此参数用于配置滤波器时钟，不影响时基单元功能
	TIM_TimeBaseInitStructure.TIM_CounterMode = TIM_CounterMode_Up; //计数器模式，选择向上计数
	TIM_TimeBaseInitStructure.TIM_Period = 100 - 1;                 //计数周期，即ARR的值(间接控制PWM频率)，这里是99，一般不改ARR这个，改PSC的值来控制频率
	//PWM波的频率：72000000Hz/(PSC+1)/(ARR+1)
	TIM_TimeBaseInitStructure.TIM_Prescaler = 65536 - 1;               //预分频器，即PSC的值，这里是37
	TIM_TimeBaseInitStructure.TIM_RepetitionCounter = 0;            //重复计数器，高级定时器才会用到
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseInitStructure);             //将结构体变量交给TIM_TimeBaseInit，配置TIM3的时基单元
	
	/*输出比较初始化*/ 
	TIM_OCInitTypeDef TIM_OCInitStructure;							//定义结构体变量
	TIM_OCStructInit(&TIM_OCInitStructure);                         //结构体初始化，若结构体没有完整赋值
	                                                                //则最好执行此函数，给结构体所有成员都赋一个默认值
	                                                                //避免结构体初值不确定的问题
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;               //输出比较模式，选择PWM模式1
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High;       //输出极性，选择为高，若选择极性为低，则输出高低电平取反
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;   //输出使能
	TIM_OCInitStructure.TIM_Pulse = 0;								//初始的CCR值(占空比),但也可以使用PWM_SetCompare函数单独设置CCR，如果使用PWM_SetCompare，则这里一般设置为0
	TIM_OC3Init(TIM3, &TIM_OCInitStructure);                        //将结构体变量交给TIM_OC3Init，配置TIM3的输出比较通道3
	
	/*TIM3中断使能，用于PWM输出指定数目的脉冲*/
	TIM_ITConfig(TIM3, TIM_IT_Update, ENABLE);
	TIM_ClearFlag(TIM3, TIM_FLAG_Update);     //清除中断标志位，防止程序开始就进入中断
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);  //中断分组
	
	NVIC_InitTypeDef NVIC_InitStructure;					//定义结构体变量
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;			//选择配置NVIC的TIM3线
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//指定NVIC线路使能
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;		//指定NVIC线路的抢占优先级,这里默认为0(可选0~3)，越小越优先
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;		//指定NVIC线路的响应优先级,这里默认为0(可选0~3)，越小越优先
	NVIC_Init(&NVIC_InitStructure);	
}

uint16_t pulse_count = 0;

/**
  * 函    数：PWM产生指定数目和占空比的脉冲
  * 参    数：Pulse：要产生的脉冲数量，范围：0~65535。duty_cycle:占空比，范围0~100
  * 返 回 值：无
  * 注意事项：占空比Duty = CCR / (ARR + 1)         
  */
void PWM_Generate(uint16_t pulse,uint8_t duty_cycle){
	TIM_Cmd(TIM3, DISABLE);
	pulse_count = pulse;
	TIM_SetCounter(TIM3,0);
	TIM_SetCompare3(TIM3,duty_cycle);
	TIM_Cmd(TIM3, ENABLE);
}

void TIM3_IRQHandler(void){
    if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET) // ?????????
    {
        pulse_count--;  // ??PWM????-1
		//串口1调试Usart1_Printf("rest %d\r\n",pulse_count);
        if (pulse_count <= 0){
            TIM_Cmd(TIM3, DISABLE); // ??PWM
        }
        TIM_ClearITPendingBit(TIM3, TIM_IT_Update); // ??????
    }
}
