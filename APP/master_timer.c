#include "master_timer.h"

void ProcessChannelOut()
{
	uint8_t i=0;
	if (ui16PulseOutTimerIndex==0xFFFF)
	{
		return;
	}
	if (ui16PulseOutTimerIndex==0)
	{
		//处理脉冲	
		COIN_CHANNEL[ucCoinOutChannel-1]|=1;
		coin_channel(COIN_CHANNEL);		
		ui16PulseOutTimerIndex++;
#ifdef DEBUG
		printf("Norm p Start\r\n");
#endif
	}
	else
	{
		if (ui16PulseOutTimerIndex<ui16PulseOutTimerCount)
		{
			ui16PulseOutTimerIndex++;
		}
		else
		{
			ucCoinOutEnable=FALSE;
			ui16PulseOutTimerIndex=0xFFFF;
			//ucWaitNextPulse=FALSE;
			//清空脉冲
			for(i=0;i<6;i++)
			{
				COIN_CHANNEL[i]=0;                                                                                                                                                                                                                                                                                                                                                                                                                               
			}
			coin_channel(COIN_CHANNEL);
			if (ucPulseOutType==PULSE_OUT_NA)
			{
#ifdef DEBUG
		printf("Norm p end \r\n");
#endif
			}
			ucCoinOutChannel=0;
		}
	}
}

void TIM2_Init(void)//100ms
{
    timer_parameter_struct tim_struct= {0};    
    rcu_periph_clock_enable(RCU_TIMER2);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP; 
    tim_struct.prescaler = (1200 - 1);  // 120MHz / 1200 = 100kHz
    tim_struct.period = (10000 - 1);  // 10000 / 100khz = 100ms
    
    timer_init(TIMER2, &tim_struct);

    nvic_irq_enable(TIMER2_IRQn, 0, 1);
    
    timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    timer_enable(TIMER2);
}
void TIM3_Init(void)//15ms
{
    timer_parameter_struct tim_struct= {0};   
    rcu_periph_clock_enable(RCU_TIMER3);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP;  // 
    tim_struct.prescaler = (1200 - 1);  // 120MHz / 1200 = 100kHz
    tim_struct.period = (1500 - 1);  //  1500 / 100khz  =15ms
    
    timer_init(TIMER3, &tim_struct);
    
    nvic_irq_enable(TIMER3_IRQn, 0, 0);
    
    timer_interrupt_flag_clear(TIMER3, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER3, TIMER_INT_UP);
    timer_enable(TIMER3);
}
void TIM4_Init(void)//250ms
{
    timer_parameter_struct tim_struct= {0}; 
    rcu_periph_clock_enable(RCU_TIMER4);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP;  //
    tim_struct.prescaler = (1200 - 1);  // 120MHz / 1200 = 100kHz
    tim_struct.period = (25000 - 1);  // 100khz / 25000 = 4hz  =250ms
    
    timer_init(TIMER4, &tim_struct);
    
    nvic_irq_enable(TIMER4_IRQn, 0, 2);
    
    timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER4, TIMER_INT_UP);
    timer_enable(TIMER3);
}
void TIMx_Init(void)
{
	TIM2_Init();
	TIM3_Init();
	TIM4_Init();
}
void TIMER2_IRQHandler(void)//100ms
{
	if(SET == timer_interrupt_flag_get(TIMER2, TIMER_INT_FLAG_UP))
	{
		timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
	}
	//投币机
	if (ucSendCoinCommandIndex>=2)
	{
		AddDataToQueue(SEND_COIN_COMMAND,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
		ucSendCoinCommandIndex=0;
	}
	else
	{
		ucSendCoinCommandIndex++;
	}

}
void TIMER3_IRQHandler(void)//15ms
{
    if(SET == timer_interrupt_flag_get(TIMER3, TIMER_INT_FLAG_UP))
		{
       timer_interrupt_flag_clear(TIMER3, TIMER_INT_FLAG_UP);				
    }
		if (ucCoinOutEnable)
		{
			ProcessChannelOut();
		}
}
void TIMER4_IRQHandler(void)//250ms
{
    if(SET == timer_interrupt_flag_get(TIMER4, TIMER_INT_FLAG_UP))
		{
        timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_UP);			
        
    }
}
