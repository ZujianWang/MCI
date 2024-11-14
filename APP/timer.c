#include "timer.h"

static __IO uint32_t timer1_val = 0;

void ProcessChannelOut()
{
	uint8_t i=0;
	if (ui16PulseOutTimerIndex==0xFFFF)
	{
		return;
	}
	if (ui16PulseOutTimerIndex==0)
	{
		if (ucPulseOutType==PULSE_OUT_CARD)
		{
			uint8_t isNotFoundPulse=2;
			if(ucMultiPulseDelay>=MULTI_PULSE_INTERVAL_COUNT)
			{
				ucMultiPulseDelay=0;
				if (ucMultiChannelPulses[ucMultiPulseIndex][ucMultipulseCoinIndex]==1)
				{
					isNotFoundPulse=0;
					COIN_CHANNEL[ucMultipulseCoinIndex+1]|=1;
					coin_channel(COIN_CHANNEL);	
#ifdef DEBUG_PLUSE
					printf("Card p Start\r\n");
					printf("ucMultipulseCoinIndex:%d\r\n",ucMultipulseCoinIndex+2);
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
				for(i=0;i<6;i++)
				{
					COIN_CHANNEL[i]=0;                                                                                                                                                                                                                                                                                                                                                                                                                               
				}
				coin_channel(COIN_CHANNEL);
				ucMultiPulseIndex=0;
				ucMultipulseCoinIndex=0;

				ucCoinOutEnable=FALSE;
				ui16PulseOutTimerIndex=0xFFFF;
				ucCoinOutChannel=0;
#ifdef DEBUG_PLUSE
				printf("m-pulse  stop\r\n");
#endif
				MemorySet((uint8_t *)&ucMultiChannelPulses,0,5*10);
			}
			else if (isNotFoundPulse==0)
			{
				uint8_t isFoundNewPulse=FALSE;
				uint8_t j;
#ifdef DEBUG_PLUSE
				printf("next p\r\n");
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
				}while(ucMultipulseCoinIndex>=0 && ucMultipulseCoinIndex<5);
				ui16PulseOutTimerIndex++;
				if(!isFoundNewPulse)
				{
					ucMultipulseCoinIndex=0;
					ucMultiPulseIndex=0;
					ucMultiChannelPulses[ucMultiPulseIndex][ucMultipulseCoinIndex]=0;
#ifdef	DEBUG_PLUSE
					printf("Not New P\r\n");
#endif
				}
				else
				{
#ifdef	DEBUG_PLUSE
					printf("New P\r\n");
#endif
				}
			}						
		}
		else
		{
			COIN_CHANNEL[ucCoinOutChannel-1]|=1;
			coin_channel(COIN_CHANNEL);
			ui16PulseOutTimerIndex++;
#ifdef DEBUG_PLUSE
		printf("Coin p Start\r\n");
#endif
		}
		if (ucCoinOutChannel == 1)
		{
			RELAY_CONTROL_ON;
			ucRelayOutputStatus=TRUE;
		}
	}
	else
	{
		if (ui16PulseOutTimerIndex<PULSE_OUT_TIMER_COUNT)
		{
			ui16PulseOutTimerIndex++;
		}
		else
		{
			ucCoinOutEnable=FALSE;
			if (ucPulseOutType!=PULSE_OUT_NA)
			{
				ui16PulseOutTimerIndex=0;
				//清空脉冲
				for(i=0;i<6;i++)
				{
					COIN_CHANNEL[i]=0;
				}
				coin_channel(COIN_CHANNEL);	
#ifdef DEBUG_PLUSE
				printf("Card p end \r\n");
#endif
			}
			else
			{
				ui16PulseOutTimerIndex=0xFFFF;
				//清空脉冲
				for(i=0;i<6;i++)
				{
					COIN_CHANNEL[i]=0;                                                                                                                                                                                                                                                                                                                                                                                                                               
				}
				coin_channel(COIN_CHANNEL);
				if (ucPulseOutType==PULSE_OUT_NA)
				{
#ifdef DEBUG_PLUSE
					printf("Coin p end \r\n");
#endif
				}
				ucCoinOutChannel=0;
			}
		}
	}	
}


void TIM1_Init(void)//1us
{
    timer_parameter_struct tim_struct = {0};
    
    rcu_periph_clock_enable(RCU_TIMER1);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP;  // ????
    tim_struct.prescaler = (12 - 1);  // 120MHz / 12 = 10MHz
    tim_struct.period = (10 - 1);  // 10 / 10MHz = 1us
    
    timer_init(TIMER1, &tim_struct);
    
    nvic_irq_enable(TIMER1_IRQn, 0, 3);
    
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER1, TIMER_INT_UP);

    timer_enable(TIMER1);
}

void TIM2_Init(void)//100ms
{
    timer_parameter_struct tim_struct= {0};    
    rcu_periph_clock_enable(RCU_TIMER2);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP; 
    tim_struct.prescaler = (1200 - 1);  // 120MHz / 1200 = 100kHz
    tim_struct.period = (10000 - 1);  // 10000 / 100khz = 100ms
    
    timer_init(TIMER2, &tim_struct);

    nvic_irq_enable(TIMER2_IRQn, 1, 0);
    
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
    
    nvic_irq_enable(TIMER3_IRQn, 0, 3);
    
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
    tim_struct.period = (20000 - 1);  // 100khz / 20000 = 5hz  =200ms
    
    timer_init(TIMER4, &tim_struct);
    
    nvic_irq_enable(TIMER4_IRQn, 1, 1);
    
    timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER4, TIMER_INT_UP);
    timer_enable(TIMER4);
}
void TIM5_Init(void)//100ms
{
    timer_parameter_struct tim_struct= {0}; 
    rcu_periph_clock_enable(RCU_TIMER5);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP; 
    tim_struct.prescaler = (12000 - 1);  // 120MHz / 12000 = 10kHz
    tim_struct.period = (1000 - 1);  	// 10khz/20000 =5hz
    
    timer_init(TIMER5, &tim_struct);
    
    nvic_irq_enable(TIMER5_IRQn, 1, 2);
    
    timer_interrupt_flag_clear(TIMER5, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER5, TIMER_INT_UP);
    timer_disable(TIMER5);
}
void TIM6_Init(void)//250ms
{
    timer_parameter_struct tim_struct= {0}; 
    rcu_periph_clock_enable(RCU_TIMER6);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP;  
    tim_struct.prescaler = (12000 - 1);  // 120MHz / 12000 = 10kHz
    tim_struct.period = (2500 - 1);  	// 2500/10kHz =250ms
    
    timer_init(TIMER6, &tim_struct);
    
    nvic_irq_enable(TIMER6_IRQn, 1, 3);
    
    timer_interrupt_flag_clear(TIMER6, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER6, TIMER_INT_UP);
    timer_enable(TIMER6);
}

void TIMx_Init(void)
{
	TIM1_Init();
	TIM2_Init();
	TIM3_Init();
	TIM4_Init();
	TIM5_Init();
	TIM6_Init();
}

void RequestData(__IO uint32_t us)
{
	timer1_val = us;
	while(timer1_val);
}

void TIMER1_IRQHandler(void)
{
	if(SET == timer_interrupt_flag_get(TIMER1, TIMER_INT_FLAG_UP))
	{
		 timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);
		 if(timer1_val) --timer1_val;
	}			
}

void TIMER2_IRQHandler(void)//100ms
{
	if(SET == timer_interrupt_flag_get(TIMER2, TIMER_INT_FLAG_UP))
	{
		timer_interrupt_flag_clear(TIMER2, TIMER_INT_FLAG_UP);
	}
	if(runConfig.DeviceType == PAYTEF)
	{
		if (ucPaytefWaitLabel == TELEVEND_CMD_RESET)
		{
			if (ucTelevendCommandWaitIndex >= TELEVEND_CMD_DELAY)
			{	
				AddDataToQueue(TELEVEND_CMD_RESET, (typQueuePoint*)&TelevendCommandBufferPoint, (uint8_t*)&TelevendCommandBuffer);
				AddDataToQueue(SEND_PAYTEF_COMMAND, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
				ucTelevendCommandWaitIndex = 0;
			}
			else
			{
				ucTelevendCommandWaitIndex++;
			}					
		}
		else
		{
			//发送paytef命令
			if (ucTelevendCommandWaitIndex >= TELEVEND_CMD_DELAY && TelevendCommandBufferPoint.QueueLen > 0)
			{
				//在其他通信中，直接修改ucTelevendCommandWaitIndex的值
				AddDataToQueue(SEND_PAYTEF_COMMAND, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
			}
			else
			{
				ucTelevendCommandWaitIndex++;
			}
		}
		if (ui16StartToWaitPulse>0)
		{
			ui16StartToWaitPulse++;
		}
		if(ucPaytefWaitLabel>0)
		{
			AddDataToQueue(CHECK_PAYTEF_UART_BUFFER, (typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
		}	
	}
	else
	{
			//发送Nayax命令
		if(ucTelevendCommandWaitIndex>=NAYAX_ALIVE_DELAY && TelevendCommandBufferPoint.QueueLen>0)
		{
			AddDataToQueue(SEND_NAYAX_COMMAND, (typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);	
			if (ucNayaxWaitLabel==NAYAX_WAIT_FLOW_PULSE)
			{
				ucTelevendCommandWaitIndex=0;
			}
		}
		else
		{
			ucTelevendCommandWaitIndex++;
			if (TelevendCommandBufferPoint.QueueLen==0 && ucNayaxWaitLabel==NAYAX_WAIT_FLOW_PULSE && ucTelevendCommandWaitIndex>=NAYAX_ALIVE_DELAY)
			{
				AddDataToQueue(NAYAX_SEND_ALIVE, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
			}
		}
		
		if(ucNayaxWaitLabel>0)
		{
			AddDataToQueue(CHECK_NAYAX_UART_BUFFER, (typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
		}
	}

	//投币机
	if (ucSendCoinCommandIndex>2)
	{
		AddDataToQueue(SEND_COIN_COMMAND,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
		ucSendCoinCommandIndex=0;
	}
	else
	{
		ucSendCoinCommandIndex++;
	}

}
void TIMER3_IRQHandler(void)//15.62ms
{
	if(SET == timer_interrupt_flag_get(TIMER3, TIMER_INT_FLAG_UP))
	{
		 timer_interrupt_flag_clear(TIMER3, TIMER_INT_FLAG_UP);				
	}
	if (ucPulseOutType==PULSE_OUT_CARD)
	{
		ucCoinOutEnable=TRUE;
	}
	
	if (ucCoinOutEnable)
	{
		ProcessChannelOut();
	}
		
	AddDataToQueue(CHECK_LED,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
	//检测外部电源是否有电，解决掉电后电容未放完电外部电源来电的触摸屏显示问题
	if((!gpio_input_bit_get(GPIOC,GPIO_PIN_13))&&(!gpio_output_bit_get(TOUCHSCREEN_POWER_GPIO,TOUCHSCREEN_POWER_PIN)))
	{
		gpio_bit_set(TOUCHSCREEN_POWER_GPIO, TOUCHSCREEN_POWER_PIN);
	}
}
void TIMER4_IRQHandler(void)//200ms
{
	if(SET == timer_interrupt_flag_get(TIMER4, TIMER_INT_FLAG_UP))
	{
			timer_interrupt_flag_clear(TIMER4, TIMER_INT_FLAG_UP); 
	}
	if(runConfig.Module4GContinousConnection || IsConnectServer)
	{
		//处理发送命令
		if(ucModule4GCommand == QISEND)
		{
			if(ucTCPConnectDelayIndex < ucTCPConnectDelayCount)
			{
				ucTCPConnectDelayIndex++;
			}
			else
			{
				ucTCPConnectDelayIndex=0;
				AddDataToQueue(SEND_4G_COMMAND,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
			}		
		}
		else
		{
			if(ucModule4GCommandIndex < ucModule4GCommandCount)
			{
				ucModule4GCommandIndex++;
			}
			else
			{
				ucModule4GCommandIndex=0;
				AddDataToQueue(SEND_4G_COMMAND,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
			}
		}
		//处理接收
		if(IsProcessReceive)
		{
			if(ucModule4GCommand == QISEND)
			{
				if(ucTCPReceiveIndex < ucTCPReceiveCount)
				{
					ucTCPReceiveIndex++;
				}
				else
				{
					AddDataToQueue(CHECK_4G_UART_BUFFER,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
					ucTCPReceiveIndex = 0;
				}
			}
			else
			{
				if(ucTCPReceiveIndex < 5)
				{
					ucTCPReceiveIndex++;
				}
				else
				{
					AddDataToQueue(CHECK_4G_UART_BUFFER,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
					ucTCPReceiveIndex = 0;
				}
			}
		}
	}
	else if(ucModule4GCommand != IDLE)
	{
		ucModule4GCommand = IDLE;
		AddDataToQueue(SEND_4G_COMMAND,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
	}
	
	if(BattChargeIndex < BattChargeCount)//超级电容充放电
	{
		if(gpio_input_bit_get(GPIOA,GPIO_PIN_0) == RESET)
		{
			gpio_bit_set(GPIOA,GPIO_PIN_0);//电容持续充电
		}
		BattChargeIndex++;
	}
	else
	{
		BattChargeIndex = 0;
		AddDataToQueue(CHECK_BATT,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
//		if(BattChargeFlag == 0)
//		{
//			BattChargeFlag = 1;
//			AddDataToQueue(CHECK_BATT,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
//		}
//		else
//		{
//			AddDataToQueue(CHECK_BATT,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
//		}
	}
	
}
void TIMER5_IRQHandler(void)//100ms
{
	if(SET == timer_interrupt_flag_get(TIMER5, TIMER_INT_FLAG_UP))
	{
		timer_interrupt_flag_clear(TIMER5, TIMER_INT_FLAG_UP);
	}	
	AddDataToQueue(CHECK_PARA_BUFFER,(typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
	timer_disable(TIMER5);
}

void TIMER6_IRQHandler(void)//250ms
{
	if(SET == timer_interrupt_flag_get(TIMER6, TIMER_INT_FLAG_UP))
	{
		 timer_interrupt_flag_clear(TIMER6, TIMER_INT_FLAG_UP);	
	}
	if (ucDAMCommandWaitIndex > DAM_CMD_DELAY)
	{	
		AddDataToQueue(GET_TEMPERTURE_DATA, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
		AddDataToQueue(SEND_DAM_COMMAND, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
		AddDataToQueue(CHECK_DAM_BUFFER, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
		ucDAMCommandWaitIndex = 0;
	}
	else
	{
		ucDAMCommandWaitIndex++;
	}	
	
	if (SendSensorDataIndex > (runConfig.DAMQueryDelaySec*4))
	{	
		AddDataToQueue(SEND_TOUCHSREEN_DATA, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
		SendSensorDataIndex = 0;
	}
	else
	{
		SendSensorDataIndex++;
	}		
}
