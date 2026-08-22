#include "tim4.h"
/*********************************
*函 数 名：TIM4_Init
*函数功能：TIM4_Init更新中断初始化
*参    数；None
*返 回 值；None
*备    注；	
***********************************/
void TIM4_Init(u16 xms)
{
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM4, ENABLE);
	
	TIM_InternalClockConfig(TIM4);//内部时钟  72M
	
	TIM_TimeBaseInitTypeDef TIM_TimeBaseInitStruct;
	TIM_TimeBaseInitStruct.TIM_ClockDivision=TIM_CKD_DIV1;//1分频
	TIM_TimeBaseInitStruct.TIM_CounterMode=TIM_CounterMode_Up;//计数方式
	TIM_TimeBaseInitStruct.TIM_Period=xms*1000-1;//重载值
	TIM_TimeBaseInitStruct.TIM_Prescaler=72-1;//预分频   1us
//	TIM_TimeBaseInitStruct.TIM_RepetitionCounter=0;//重复计数器	 高级定时器才可用
	
	TIM_TimeBaseInit(TIM3,&TIM_TimeBaseInitStruct);
	
	//NVIC配置
	NVIC_InitTypeDef NVIC_InitStruct;
	NVIC_InitStruct.NVIC_IRQChannel=TIM4_IRQn;//通道选择
	NVIC_InitStruct.NVIC_IRQChannelCmd=ENABLE;//使能通道
	NVIC_InitStruct.NVIC_IRQChannelPreemptionPriority=1;//抢占优先级
	NVIC_InitStruct.NVIC_IRQChannelSubPriority=1;//响应优先级
	NVIC_Init(&NVIC_InitStruct);//使能NVIC
	
	TIM_ITConfig(TIM4,TIM_IT_Update,ENABLE);
  TIM_Cmd(TIM4, ENABLE);  // 启动TIM3计数器	

}
void TIM4_IRQHandler(void)
{	
	if(TIM_GetITStatus(TIM4,TIM_IT_Update)==SET)
	{		
		KEY_Tick();	
		TIM_ClearITPendingBit(TIM4,TIM_IT_Update);
	}

}

