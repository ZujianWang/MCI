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
		if (ucIsMultiPulseAdBlueMode && !ucWaitNextPulse && (ucPulseOutType==PULSE_OUT_TOUCHLESS_ADBLUE || ucPulseOutType==PULSE_OUT_MAG_CARD_ADBLUE))
		{
			//0-找到脉冲;1-没有脉冲； 2-延迟阶段
			uint8_t isNotFoundPulse=2;
			//Mutli-pluse模式下依次输出脉冲的间隔时间为1s
			if(ucMultiPulseDelay>=MULTI_PULSE_INTERVAL_COUNT)
			{
				ucMultiPulseDelay=0;
				if (ucMultiChannelPulses[ucMultiPulseIndex][ucMultipulseCoinIndex]==1)
				{
					isNotFoundPulse=0;
					//待添加输出脉冲
					//COIN_CHANNEL  |=ucCoinTypePins[ucMultipulseCoinIndex+2];
					COIN_CHANNEL[ucMultipulseCoinIndex+1]|=1;
					coin_channel(COIN_CHANNEL);
#ifdef DEBUG
		printf("Multi p Start\r\n");
#endif
				}
				else
				{
					isNotFoundPulse=1;
				}
			}
			else
			{
				ucMultiPulseDelay++;
			}
			if (isNotFoundPulse==1)
			{
				//清空通道
				//COIN_CHANNEL  &=~ucCoinTypePins[0];
				for(i=0;i<6;i++)
				{
					COIN_CHANNEL[i]=0;
				}
				coin_channel(COIN_CHANNEL);
				
				ucMultiPulseIndex=0;
				ucMultipulseCoinIndex=0;
				ucCoinOutEnable=FALSE;
				ucWaitNextPulse=FALSE;
				ui16PulseOutTimerIndex=0xFFFF;                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    
				ucCoinOutChannel=0;
#ifdef DEBUG
		printf("m-pulse stop\r\n");
#endif
				ucCoinOutputStatus = FALSE;
//				if(DIP_ADBLUE_DOWN)
//				{
//					MemorySet((uchar *)&ucMultiChannelPulses,0,5*10); 
//				}
			}
			else if (isNotFoundPulse==0)
			{
				enum TRUE_OR_FALSE isFoundNewPulse=FALSE;
				uint8_t j;
#ifdef DEBUG
		printf("\r\nnext p\r\n");
#endif		
				ucMultiPulseIndex++;
				do
				{
					j=ucMultiPulseIndex;
					if(j==10)
					{
						ucMultiPulseIndex=1;
					}
					else
					{
						if(ucMultiChannelPulses[j][ucMultipulseCoinIndex]==1)
						{
							ucMultiPulseIndex=j;
							isFoundNewPulse=TRUE;
							break;
						}
						else
						{
							ucMultiPulseIndex=1;
						}
					}
					ucMultipulseCoinIndex--;
				}
				while(ucMultipulseCoinIndex>=0 && ucMultipulseCoinIndex<5);
				ui16PulseOutTimerIndex++;
				if(!isFoundNewPulse)
				{
					ucMultipulseCoinIndex=0;
					ucMultiPulseIndex=0;
					ucMultiChannelPulses[ucMultiPulseIndex][ucMultipulseCoinIndex]=0;
#ifdef DEBUG
	printf("Not New P\r\n");
#endif
				}
				else
				{
#ifdef DEBUG
				printf("New P\r\n");
#endif
				}
			}
		}
		else
		{
			//处理脉冲
			//COIN_CHANNEL  |=ucCoinTypePins[ucCoinOutChannel];
			
			COIN_CHANNEL[ucCoinOutChannel-1]|=1;
			coin_channel(COIN_CHANNEL);
			
			ui16PulseOutTimerIndex++;
#ifdef DEBUG
		printf("Norm p Start\r\n");
#endif
		}
		if(ucCoinOutChannel==1)
		{
			RELAY_CONTROL_ON;
			//保存继电器状态
			ucRelayOutputStatus=TRUE;
		}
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
			if (ucPulseOutType!=PULSE_OUT_NA && ucIsMultiPulseAdBlueMode && !ucWaitNextPulse)
			{
				ui16PulseOutTimerIndex=0;
				ucWaitNextPulse=TRUE;
				//处理脉冲
				//COIN_CHANNEL  &=~ucCoinTypePins[0];
				for(i=0;i<6;i++)
				{
					COIN_CHANNEL[i]=0;
				}
				coin_channel(COIN_CHANNEL);
				
#ifdef DEBUG
					printf("p end\r\n");
#endif		
			}
			else
			{
				ui16PulseOutTimerIndex=0xFFFF;
				ucWaitNextPulse=FALSE;
				//清空脉冲
 				//COIN_CHANNEL  &=~ucCoinTypePins[ucCoinOutChannel];
				
				for(i=0;i<6;i++)
				{
					COIN_CHANNEL[i]=0;                                                                                                                                                                                                                                                                                                                                                                                                                               
				}
				coin_channel(COIN_CHANNEL);
					
				//投币脉冲ucCoinOutChannel必定大于1
				if (ucPulseOutType==PULSE_OUT_NA)
				{
#ifdef DEBUG
			printf("Norm p end \r\n");
#endif
				}
				//Adblue普通模式的继电器输出直到延时结束才关闭
				if (ucCoinOutChannel==1 && !(ucPulseOutType==PULSE_OUT_TOUCHLESS_ADBLUE || ucPulseOutType==PULSE_OUT_MAG_CARD_ADBLUE))
				{
					RELAY_CONTROL_OFF;
					//保存继电器状态
					ucRelayOutputStatus=FALSE;
#ifdef DEBUG
					printf("normal card pulse stop \r\n");
#endif
				}
				ucCoinOutChannel=0;
			}
		}
	}
}

void TIM2_Init(void)//100ms
{
    timer_parameter_struct tim_struct= {0};    
    rcu_periph_clock_enable(RCU_TIMER2);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP; 
    tim_struct.prescaler = (1200 - 1);  // 120MHz / 1200 = 100kHz
    tim_struct.period = (15000 - 1);  // 10000 / 100khz = 100ms 改为200ms
    
    timer_init(TIMER2, &tim_struct);

    nvic_irq_enable(TIMER2_IRQn, 1, 1);
    
    timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER2, TIMER_INT_UP);
    timer_enable(TIMER2);
}
void TIM3_Init(void)//20ms
{
    timer_parameter_struct tim_struct= {0};   
    rcu_periph_clock_enable(RCU_TIMER3);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP;  // 
    tim_struct.prescaler = (1200 - 1);  // 120MHz / 1200 = 100kHz
    tim_struct.period = (2000 - 1);  // 100khz / 2000 = 50hz  =20ms
    
    timer_init(TIMER3, &tim_struct);
    
    nvic_irq_enable(TIMER3_IRQn, 1, 0);
    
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
    
    nvic_irq_enable(TIMER4_IRQn, 1, 2);
    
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
		if (ui16StartToWaitPulse>0)
		{
			ui16StartToWaitPulse++;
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
}
void TIMER3_IRQHandler(void)//20ms
{
    if(SET == timer_interrupt_flag_get(TIMER3, TIMER_INT_FLAG_UP))
		{
       timer_interrupt_flag_clear(TIMER3, TIMER_INT_FLAG_UP);				
       if (ucCoinOutEnable)
			{
				ProcessChannelOut();
			}
    }
}
void TIMER4_IRQHandler(void)//250ms
{
    if(SET == timer_interrupt_flag_get(TIMER4, TIMER_INT_FLAG_UP))
		{
        timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_UP);
				
        
    }
}
