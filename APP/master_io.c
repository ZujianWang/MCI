#include "master_io.h"

uint8_t COIN_CHANNEL[6];
	
void Master_IO_Init()
{
	uint8_t i;
	rcu_periph_clock_enable(RCU_AF);
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);
	rcu_periph_clock_enable(RCU_GPIOE);
	rcu_periph_clock_enable(RCU_GPIOF);
	rcu_periph_clock_enable(RCU_GPIOG);
	
	//脉冲输出引脚初始化
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
	
	//Adblue显示灯
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
	gpio_bit_set(GPIOC, GPIO_PIN_1);

	//运行指示灯
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_bit_reset(GPIOC, GPIO_PIN_0);
	
	//Relay
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	RELAY_CONTROL_OFF;
	
	//Flow_detect	
	gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
	nvic_irq_enable(EXTI3_IRQn, 3, 2);
	exti_init(EXTI_3, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_3);
	
	//Coin Alarm   botton0
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
	nvic_irq_enable(EXTI5_9_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_6);
	exti_init(EXTI_6, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_6);	
	// botton1
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
	nvic_irq_enable(EXTI5_9_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_5);
	exti_init(EXTI_5, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_5);	
	// botton2
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	nvic_irq_enable(EXTI4_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_4);
	exti_init(EXTI_4, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_4);	
	// botton3
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
//	nvic_irq_enable(EXTI3_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_3);
//	exti_init(EXTI_3, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
//	exti_interrupt_flag_clear(EXTI_3);	
	// botton4
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
	nvic_irq_enable(EXTI2_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_2);
	exti_init(EXTI_2, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_2);	


	for(i=0;i<6;i++)
	{
		COIN_CHANNEL[i]=0;
	}
	coin_channel(COIN_CHANNEL);
}

void coin_channel(uint8_t *dataBuffer)
{
	uint8_t i=0;
	gpio_bit_write(GPIOC,GPIO_PIN_4,dataBuffer[i+5]);	//EURO2_CH6
	gpio_bit_write(GPIOC,GPIO_PIN_5,dataBuffer[i+4]);	//EURO1_CH5
	gpio_bit_write(GPIOB,GPIO_PIN_0,dataBuffer[i+3]);	//CENT50_CH4
	gpio_bit_write(GPIOB,GPIO_PIN_1,dataBuffer[i+2]);	//CENT20_CH3
	gpio_bit_write(GPIOE,GPIO_PIN_8,dataBuffer[i+1]);	//CENT10_CH2
	gpio_bit_write(GPIOE,GPIO_PIN_9,dataBuffer[i]);		//TOKEN_CH1
}


//流量检测
void EXTI3_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_3)) 
	{
		exti_interrupt_flag_clear(EXTI_3);
	}
	if(gpio_input_bit_get(GPIOC,GPIO_PIN_3) == RESET)
	{
#ifdef DEBUG_IOINTERRUPUTER
		printf("Flow Detect\r\n");
#endif
		if(ucBottonPluse > 0)
		{
			ucBottonPluse--;
			if(ucBottonPluse == 0)
			{
				RELAY_CONTROL_OFF;
				ucRelayOutputStatus=FALSE;
			}
		}		
	}
	else if(gpio_input_bit_get(GPIOE,GPIO_PIN_3) == RESET)
	{
		AddDataToQueue(Sever_Alarm,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		Alarm[3] |= 1;		
		IsConnectServer = TRUE;
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
		if(runConfig.Module4GContinousConnection)
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
		}
#ifdef DEBUG_IOINTERRUPUTER
		printf("Connecting Server Alarm3\r\n");
#endif
	}
	else
	{
#ifdef DEBUG_IOINTERRUPUTER
		printf("Unknow interuputer\r\n");
#endif
	}
}

void EXTI2_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_2)) 
	{
		exti_interrupt_flag_clear(EXTI_2);
		AddDataToQueue(Sever_Alarm,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		Alarm[4] |= 1;		
		IsConnectServer = TRUE;
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
		if(runConfig.Module4GContinousConnection)
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
		}
#ifdef DEBUG_IOINTERRUPUTER
		printf("Connecting Server Alarm4\r\n");
#endif
	}
}

void EXTI4_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_4)) 
	{
		exti_interrupt_flag_clear(EXTI_4);
		AddDataToQueue(Sever_Alarm,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		Alarm[2] |= 1;
		IsConnectServer = TRUE;
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
		if(runConfig.Module4GContinousConnection)
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
		}
#ifdef DEBUG_IOINTERRUPUTER		
		printf("Connecting Server Alarm2\r\n");
#endif
	}
}

void EXTI5_9_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_5)) 
	{
		exti_interrupt_flag_clear(EXTI_5);
		AddDataToQueue(Sever_Alarm,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		Alarm[1] |= 1;
		IsConnectServer = TRUE;
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
		if(runConfig.Module4GContinousConnection)
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
		}
#ifdef DEBUG_IOINTERRUPUTER		
		printf("Connecting Server Alarm1\r\n");		
#endif	
	}
	if (RESET != exti_interrupt_flag_get(EXTI_6)) 
	{
		exti_interrupt_flag_clear(EXTI_6);
		AddDataToQueue(Sever_Alarm,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		Alarm[0] |= 1;
		IsConnectServer = TRUE;
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
		if(runConfig.Module4GContinousConnection)
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
		}
#ifdef DEBUG_IOINTERRUPUTER		
		printf("Connecting Server Alarm0\r\n");		
#endif
	}
}	
