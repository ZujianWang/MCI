#include "master_timer.h"

void ProcessChannelOut()
{
	uint8_t i=0;
	if(ucPulseOutType==PULSE_OUT_COIN)//处理投币脉冲
	{
		if(ui16PulseOutTimerIndex==0)
		{
			COIN_CHANNEL[ucCoinOutChannel-1]|=1;
			coin_channel(COIN_CHANNEL);		
			ui16PulseOutTimerIndex++;
#ifdef DEBUG
		printf("oin p Start\r\n");
#endif
		}
		if (ui16PulseOutTimerIndex<ui16PulseOutTimerCount)
		{
			ui16PulseOutTimerIndex++;
		}
		else
		{
			ucCoinOutEnable=FALSE;
			ui16PulseOutTimerIndex=0xFFFF;
			//清空脉冲
			for(i=0;i<6;i++)
			{
				COIN_CHANNEL[i]=0;                                                                                                                                                                                                                                                                                                                                                                                                                               
			}
			coin_channel(COIN_CHANNEL);
			ucPulseOutType=PULSE_OUT_NA;
			ucCoinOutChannel=0;
#ifdef DEBUG
		printf("Coin p end \r\n");
#endif		
		}
		
	}
	else if(ucPulseOutType==PULSE_OUT_CARD)//处理卡脉冲
	{
		if(ui16PulseOutTimerIndex==0)
		{
			COIN_CHANNEL[ucCoinOutChannel-1]|=1;
			coin_channel(COIN_CHANNEL);	
			ui16PulseOutTimerIndex++;
#ifdef DEBUG
		printf("Card p start \r\n");
#endif
		}
		if(ui16PulseOutTimerIndex<ui16PulseOutTimerCount)
		{
			ui16PulseOutTimerIndex++;
		}
		else
		{
			ui16PulseOutTimerIndex=0xFFFF;
			ucCoinOutEnable=FALSE;
			//清空脉冲
			for(i=0;i<6;i++)
			{
				COIN_CHANNEL[i]=0;                                                                                                                                                                                                                                                                                                                                                                                                                               
			}
			coin_channel(COIN_CHANNEL);			
			ucPulseOutType=PULSE_OUT_NA;
			ucCoinOutChannel=0;
#ifdef DEBUG
		printf("Card p end \r\n");
#endif			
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
    tim_struct.period = (1562 - 1);  //  1562 / 100khz  =15.62ms
    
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
	
	if (ucNayaxWaitLabel == TELEVEND_CMD_RESET)
	{
		if (ucNayaxCommandWaitIndex >= TELEVEND_CMD_DELAY)
		{	
			AddDataToQueue(TELEVEND_CMD_RESET, (typQueuePoint*)&PaytefCommandBufferPoint, (uint8_t*)&PaytefCommandBuffer);
			AddDataToQueue(SEND_PAYTEF_COMMAND, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
			ucNayaxCommandWaitIndex = 0;
		}
		else
		{
			ucNayaxCommandWaitIndex++;
		}					
	}
	else
	{
		//发送paytef命令
		if (ucNayaxCommandWaitIndex >= TELEVEND_CMD_DELAY && PaytefCommandBufferPoint.QueueLen > 0)
		{
			//在其他通信中，直接修改ucNayaxCommandWaitIndex的值
			AddDataToQueue(SEND_PAYTEF_COMMAND, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
		}
		else
		{
			ucNayaxCommandWaitIndex++;
		}
	}
	if(ucNayaxWaitLabel>0)
	{
		AddDataToQueue(CHECK_PAYTEF_UART_BUFFER, (typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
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
