#include "master_io.h"

void Master_IO_Init()
{
	uint8_t i;
	rcu_periph_clock_enable(RCU_AF);//初始化各引脚时钟及复用时钟
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);
	rcu_periph_clock_enable(RCU_GPIOE);
	rcu_periph_clock_enable(RCU_GPIOF);
	rcu_periph_clock_enable(RCU_GPIOG);
	
	//投币及刷卡脉冲输出引脚初始化
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);

	//运行指示灯
	gpio_init(RUN_LED_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, RUN_LED_PIN);
	RUN_LED_OFF;	
	//Televend
	gpio_init(TELEVEND_LED_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, TELEVEND_LED_PIN);
	TELEVEND_LED_OFF;	
	//Adblue显示灯
	gpio_init(ADBLUE_LED_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, ADBLUE_LED_PIN);
	ADBLUE_LED_OFF;
	//BATT_LED
	gpio_init(BATT_LED_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, BATT_LED_PIN);
	BATT_LED_OFF;
	
	//
	gpio_init(B_LED_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, B_LED_PIN);
	B_LED_OFF;	
	//
	gpio_init(C_LED_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, C_LED_PIN);
	C_LED_OFF;
	
	//Relay
	gpio_init(RELAY_CONTROL_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, RELAY_CONTROL_PIN);
	RELAY_CONTROL_OFF;
	
	
	//Flow_detect	
	gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	nvic_irq_enable(EXTI0_IRQn, 3, 2);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOC,GPIO_PIN_SOURCE_0);
	exti_init(EXTI_0, EXTI_INTERRUPT, EXTI_TRIG_RISING);
	exti_interrupt_flag_clear(EXTI_0);
	// botton4
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
	nvic_irq_enable(EXTI2_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_2);
	exti_init(EXTI_2, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_2);	
	// botton3
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
	nvic_irq_enable(EXTI3_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_3);
	exti_init(EXTI_3, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_3);	
	// botton2
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	nvic_irq_enable(EXTI4_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_4);
	exti_init(EXTI_4, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_4);		
	// botton1
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
	nvic_irq_enable(EXTI5_9_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_5);
	exti_init(EXTI_5, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_5);	
	//Coin Alarm   botton0
	gpio_init(GPIOE, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
	nvic_irq_enable(EXTI5_9_IRQn,3,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_6);
	exti_init(EXTI_6, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_6);	
	
	//VBATT_DET
	gpio_init(GPIOD, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_7);
//	nvic_irq_enable(EXTI5_9_IRQn,3,3);
//	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOD,GPIO_PIN_SOURCE_7);
//	exti_init(EXTI_7, EXTI_INTERRUPT, EXTI_TRIG_RISING);
//	exti_interrupt_flag_clear(EXTI_7);

	//VCC12V_DET
	gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_13);
	nvic_irq_enable(EXTI10_15_IRQn,2,3);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOC,GPIO_PIN_SOURCE_13);
	exti_init(EXTI_13, EXTI_INTERRUPT, EXTI_TRIG_RISING);
	exti_interrupt_flag_clear(EXTI_13);

	//VBATT_CTRL
	gpio_init(GPIOA, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_bit_reset(GPIOA,GPIO_PIN_0);


	for(i=0;i<6;i++)//初始化输出通道
	{
		COIN_CHANNEL[i]=0;
	}
	coin_channel(COIN_CHANNEL);
}

void coin_channel(uint8_t *dataBuffer)//通道输出处理函数
{
	uint8_t i=0;
	gpio_bit_write(GPIOC,GPIO_PIN_4,dataBuffer[i+5]);	//EURO2_CH6
	gpio_bit_write(GPIOC,GPIO_PIN_5,dataBuffer[i+4]);	//EURO1_CH5
	gpio_bit_write(GPIOB,GPIO_PIN_0,dataBuffer[i+3]);	//CENT50_CH4
	gpio_bit_write(GPIOB,GPIO_PIN_1,dataBuffer[i+2]);	//CENT20_CH3
	gpio_bit_write(GPIOE,GPIO_PIN_8,dataBuffer[i+1]);	//CENT10_CH2
	gpio_bit_write(GPIOE,GPIO_PIN_9,dataBuffer[i]);		//TOKEN_CH1
}


//指示灯处理函数，远程升级后触发，投币及刷卡后上传信息处理
void ProcessLEDStatus()
{
	static uint8_t i=0,j=0;
	if(i>=5) 
	{
		i=0;
		RUN_LED_TOGGLE;
	}
	else i++;
		
//	//12V检测
//	if(gpio_input_bit_get(GPIOC,GPIO_PIN_13) == RESET) BATT_LED_ON;
//	else BATT_LED_OFF;
	//电容指示灯定时检测
//	gpio_bit_reset(GPIOA,GPIO_PIN_0);//停止电容充电
//	RequestData(100000);
//	if(gpio_input_bit_get(GPIOD,GPIO_PIN_7)==SET) BATT_LED_ON;//电容损坏，故障指示灯亮起
//	else BATT_LED_OFF;
//	gpio_bit_set(GPIOA,GPIO_PIN_0);//开始电容充电

	//若存在远程升级包，每天02:00:00检查更新
	if((CurrentTime[5] == 2 && CurrentTime[6] == 0 && CurrentTime[7] == 0)&&(RemoteUpdataFlag == TRUE))
	{
#ifdef DEBUG_OTA
		printf("Version:%02d.%02d.%02d\r\n",ucVersionValue[0],ucVersionValue[1],ucVersionValue[2]);
		printf("Jump to new version!!\nPlease Wait!!\n");
#endif	
		for(;;);
	}

		//投币及刷卡后在4G模块空闲时触发4G模块上传信息
	if(SendCoinDataBufferPoint.QueueLen>0||TelevendRecordBufferPoint.QueueLen>0)
	{
		if(runConfig.Module4GContinousConnection&&(ucModule4GSubCommand==Sever_KeepAlive))
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
			IsConnectServer = TRUE;
		}
	}
	
}

//超级电容检测
void Detect_BATT()
{
	gpio_bit_reset(GPIOA,GPIO_PIN_0);//关闭电容充电
	RequestData(100000);//等待三极管电平变化
	if(gpio_input_bit_get(GPIOD,GPIO_PIN_7))//电容损坏
	{
		BATT_LED_ON;
		//触发电容损坏报警
		AddDataToQueue(Sever_Alarm,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		Alarm[6] |= 1;		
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
#ifdef DEBUG_MAIN		
		printf("\r\n%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
		printf("BATT OFF\r\n");
#endif		
	}
	else//电容良好
	{
		BATT_LED_OFF;
#ifdef DEBUG_MAIN		
		printf("\r\n%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
		printf("BATT ON\r\n");
#endif		
	}
	gpio_bit_set(GPIOA,GPIO_PIN_0);//电容充电
}

//流量检测
void EXTI0_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_0)) 
	{
		exti_interrupt_flag_clear(EXTI_0);
	}
#ifdef DEBUG_MAIN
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

//按钮4报警
void EXTI2_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_2)) 
	{
		exti_interrupt_flag_clear(EXTI_2);
	}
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
#ifdef DEBUG_MAIN
	printf("%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
	printf("Connecting Server Alarm4\r\n");
#endif
}

//按钮3报警
void EXTI3_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_3)) 
	{
		exti_interrupt_flag_clear(EXTI_3);
	}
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
#ifdef DEBUG_MAIN
	printf("%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
	printf("Connecting Server Alarm3\r\n");
#endif
}
//按钮2报警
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
#ifdef DEBUG_MAIN		
		printf("%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
		printf("Connecting Server Alarm2\r\n");
#endif
	}
}

void EXTI5_9_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_5)) //按钮1报警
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
#ifdef DEBUG_MAIN	
		printf("%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
		printf("Connecting Server Alarm1\r\n");	
#endif	
	}
	if (RESET != exti_interrupt_flag_get(EXTI_6)) //按钮0报警
	{
		exti_interrupt_flag_clear(EXTI_6);
//		AddDataToQueue(Server_Remote_Begin,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);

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
#ifdef DEBUG_MAIN		
		printf("%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
		printf("Connecting Server Alarm0\r\n");	
//		printf("Remote updata\r\n");		
#endif
	}
	if (RESET != exti_interrupt_flag_get(EXTI_7)) 
	{
		exti_interrupt_flag_clear(EXTI_7);
	}
	if (RESET != exti_interrupt_flag_get(EXTI_8)) 
	{
		exti_interrupt_flag_clear(EXTI_8);
	}
	if (RESET != exti_interrupt_flag_get(EXTI_9)) 
	{
		exti_interrupt_flag_clear(EXTI_9);
	}
}	

void EXTI10_15_IRQHandler(void)
{
	if (RESET != exti_interrupt_flag_get(EXTI_10)) 
	{
		exti_interrupt_flag_clear(EXTI_10);
	}
	if (RESET != exti_interrupt_flag_get(EXTI_11)) 
	{
		exti_interrupt_flag_clear(EXTI_11);
		WkUartProcess();
	}
	if (RESET != exti_interrupt_flag_get(EXTI_12)) 
	{
		exti_interrupt_flag_clear(EXTI_12);
	}
	if (RESET != exti_interrupt_flag_get(EXTI_13)) //220V电源检测
	{
		exti_interrupt_flag_clear(EXTI_13);
		//软件消抖 //等待三极管电平看是否变化
		RequestData(500000);
		if(gpio_input_bit_get(GPIOC,GPIO_PIN_13))
		{
			gpio_bit_reset(TOUCHSCREEN_POWER_GPIO, TOUCHSCREEN_POWER_PIN);//断电关闭触摸屏
			gpio_bit_reset(GPIOA,GPIO_PIN_0);//断开电容充电
			AddDataToQueue(Sever_Alarm,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
			Alarm[5] |= 1;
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
#ifdef DEBUG_MAIN		
			printf("%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
			printf("External Power OFF\r\n");
#endif			
		}
	}
	if (RESET != exti_interrupt_flag_get(EXTI_14)) 
	{
		exti_interrupt_flag_clear(EXTI_14);
	}
	if (RESET != exti_interrupt_flag_get(EXTI_15)) 
	{
		exti_interrupt_flag_clear(EXTI_15);
	}
}