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
			//0-ÕÒµ½Âö³å;1-Ã»ÓÐÂö³å£» 2-ÑÓ³Ù½×¶Î
			uint8_t isNotFoundPulse=2;
			//Mutli-pluseÄ£Ê½ÏÂÒÀ´ÎÊä³öÂö³åµÄ¼ä¸ôÊ±¼äÎª1s
			if(ucMultiPulseDelay>=MULTI_PULSE_INTERVAL_COUNT)
			{
				ucMultiPulseDelay=0;
				if (ucMultiChannelPulses[ucMultiPulseIndex][ucMultipulseCoinIndex]==1)
				{
					isNotFoundPulse=0;
					//´ýÌí¼ÓÊä³öÂö³å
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
				//Çå¿ÕÍ¨µÀ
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
			//´¦ÀíÂö³å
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
			//±£´æ¼ÌµçÆ÷×´Ì¬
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
				//´¦ÀíÂö³å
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
				//Çå¿ÕÂö³å
 				//COIN_CHANNEL  &=~ucCoinTypePins[ucCoinOutChannel];
				
				for(i=0;i<6;i++)
				{
					COIN_CHANNEL[i]=0;                                                                                                                                                                                                                                                                                                                                                                                                                               
				}
				coin_channel(COIN_CHANNEL);
					
				//Í¶±ÒÂö³åucCoinOutChannel±Ø¶¨´óÓÚ1
				if (ucPulseOutType==PULSE_OUT_NA)
				{
#ifdef DEBUG
			printf("Norm p end \r\n");
#endif
				}
				//AdblueÆÕÍ¨Ä£Ê½µÄ¼ÌµçÆ÷Êä³öÖ±µ½ÑÓÊ±½áÊø²Å¹Ø±Õ
				if (ucCoinOutChannel==1 && !(ucPulseOutType==PULSE_OUT_TOUCHLESS_ADBLUE || ucPulseOutType==PULSE_OUT_MAG_CARD_ADBLUE))
				{
					RELAY_CONTROL_OFF;
					//±£´æ¼ÌµçÆ÷×´Ì¬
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
    tim_struct.period = (10000 - 1);  // 10000 / 100khz = 100ms
    
    timer_init(TIMER2, &tim_struct);

    nvic_irq_enable(TIMER2_IRQn, 0, 1);
    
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
		
//		if (ucNayaxWaitLabel == TELEVEND_CMD_RESET)
//			{
//				if (ucNayaxCommandWaitIndex >= TELEVEND_RESET_DELAY)
//				{
//					AddDataToQueue(TELEVEND_CMD_RESET, (typQueuePoint*)&nayaxCommandQueuePoint, (uchar*)&ucNayaxCommandBuffer);
//					AddDataToQueue(SEND_NAYAX_COMMAND, (typQueuePoint*)&highEventQueuePoint, (uchar*)&highEventQueue);
//					ucNayaxCommandWaitIndex = 0;
//				}
//				else
//				{
//					ucNayaxCommandWaitIndex++;
//				}					
//			}
//			else
//			{
//				//å‘é€Nayaxå‘½ä»¤
//				if (ucNayaxCommandWaitIndex >= TELEVEND_CMD_DELAY && nayaxCommandQueuePoint.ui16QueueLen > 0)
//				{
//					//åœ¨å…¶å®ƒæ–¹æ³•ä¸­ï¼Œç›´æŽ¥ä¿®æ”¹ucNayaxCommandWaitIndexå€¼
//					//ä¸å†è¿™é‡Œæ¸…0
//					AddDataToQueue(SEND_NAYAX_COMMAND, (typQueuePoint*)&highEventQueuePoint, (uchar*)&highEventQueue);
//				}
//				else
//				{
//					ucNayaxCommandWaitIndex++;
//				}
//			}
//			if (ui16StartToWaitPulse>0)
//			{
//				ui16StartToWaitPulse++;
//			}
//			if(ucNayaxWaitLabel>0)
//			{
//				AddDataToQueue(CHECK_TOUCHLESS_CARD_UART_BUFFER, (typQueuePoint *)&highEventQueuePoint,(uchar *)&highEventQueue);
//			}		
		
		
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
