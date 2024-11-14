#include "coin.h"

/**
*@brief: 投币机串口初始化
*@param  波特率：9600
*@retval NONE
*/
void coin_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	
	rcu_periph_clock_enable(COIN_USART_RCC);
	//PC12:TX  PD2:RX
	gpio_init(COIN_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, COIN_USART_TX_PIN);
	gpio_init(COIN_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, COIN_USART_RX_PIN);
	
	//配置COIN_USART的工作参数
	usart_deinit(COIN_USART);
	usart_baudrate_set(COIN_USART, 9600U);        //波特率
	usart_parity_config(COIN_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(COIN_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(COIN_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(COIN_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(COIN_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(COIN_USART);
	
	usart_interrupt_enable(COIN_USART, USART_INT_RBNE);
  nvic_irq_enable(UART4_IRQn,0,0);
}

/**
*@brief: COIN_USART发送一个字节
*@param data：待发送字节
*@retval NONE
*/
void coin_uart_send_byte(uint8_t data)
{
	usart_data_transmit(COIN_USART, data);	
	while(usart_flag_get(COIN_USART, USART_FLAG_TBE)==RESET);
}

/**
*@brief: COIN_USART发送字符串
*@param data：待发送字符串指针
*@param datalen：待发送字符串长度
*@retval NONE
*/
void coin_uart_send_data(const uint8_t *data,uint16_t datalen)
{
	uint32_t i = 0;
	for(i=0;i<datalen;i++)
	{
		usart_data_transmit(COIN_USART, *data++);	
		while(usart_flag_get(COIN_USART, USART_FLAG_TBE)==RESET);
//		coin_uart_send_byte(*data++);
	}
}

//COIN_USART接收中断
void UART4_IRQHandler(void){
	uint8_t temp;
	uint8_t defaultLength=0;
	if(SET == usart_interrupt_flag_get(UART4, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(UART4, USART_INT_FLAG_RBNE);
		temp = usart_data_receive(UART4);		
		AddDataToQueue(temp,(typQueuePoint *)&CoinInBufferPoint,(uint8_t *)&CoinInBuffer);
	}
	if(ucCoinValidatorStatus==QUERY_COIN_VALIDATOR)
	{
		defaultLength=sizeof(ucDefaultCoinBytes);
	}
	else if(ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR)
	{
		defaultLength=5;
	}
	else
	{
		defaultLength=4;
	}
	if(CoinInBufferPoint.QueueLen>=defaultLength)
	{
		AddDataToQueue(CHECK_COIN_UART_BUFFER, (typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
	}	
}

uint8_t CheckCoinPackageValid(uint8_t *dataBuffer,uint8_t bufferLength)
{
	uint8_t i=0;
	uint16_t sum=0;
	for (i=0;i<bufferLength;i++)
	{
		sum+=dataBuffer[i];
	}
	return (sum%256 == 0);
}

uint8_t FindCoinInBufferDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint16_t i=bufferIndex;	
	do{      
		if (dataBuffer[i]==COIN_FRAME_HEADER1 && dataBuffer[i+2]==COIN_FRAME_HEADER3 &&	dataBuffer[i+3]==COIN_FRAME_HEADER4)
		{
			if (dataBuffer[i+1]==COIN_FRAME_HEADER2)//01 0B 02 00
			{
				if (CheckCoinPackageValid((uint8_t *)&dataBuffer[i],bufferLength))
				{
					*ui16CurrentBufferHeadIndex=i;
					return QUERY_COIN_RETURN;
				}
			}
			else if(dataBuffer[i+1]==COIN_FRAME_HEADER2_COMMAND || dataBuffer[i+1]==COIN_FRAME_HEADER5_COMMAND)//01 00/FD 02 00
			{
				*ui16CurrentBufferHeadIndex=i;
				return COMMAND_COIN_RETURN;
			}
		}		
		i++;
	} 
	while (i<bufferLength-1);
	*ui16CurrentBufferHeadIndex=i+2;
	return UNKNOW_COIN_RETURN;
}

uint8_t ProccessDataInCoinBuffer(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength)
{
	uint8_t  proccessStatus=FALSE;
	uint16_t ui16CurrentBufferHeadIndex=bufferIndex;
	uint16_t currentDataLength=0;
	uint8_t currentCoinType;

	proccessStatus=FindCoinInBufferDataHead((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],ui16CurrentBufferHeadIndex,bufferLength,(uint16_t *)&ui16CurrentBufferHeadIndex);
#ifdef DEBUG_COIN
		printf("proccessStatus:%02d\r\n",proccessStatus);
#endif	
	RequestData(2000);
	if (proccessStatus==COMMAND_COIN_RETURN)
	{	
		if (ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR)
		{
			ucCoinValidatorStatus=QUERY_COIN_VALIDATOR;
#ifdef DEBUG_MAIN
			printf("coin ini \r\n");
#endif
		}
		else if(ucCoinValidatorStatus==DISABLE_COIN_VALIDATOR)
		{
#ifdef DEBUG_COIN
			printf("coin disable \r\n");
#endif
		}
		ucQueryCoinNoResponseCount=0;
	}
	else if(proccessStatus==QUERY_COIN_RETURN)
	{
		uint8_t TypeMixCoin=0;
		uint8_t isFirstQueryAfterResert;
		isFirstQueryAfterResert=(ucCoinDataBuffer[0]==0);
#ifdef DEBUG_COIN
		printf("ucCurrentCoinIndex:%02d\r\n",ucCurrentCoinIndex);
#endif		
		if(isFirstQueryAfterResert)
		{
			MemoryCopy((uint8_t *)&ucCoinDataBuffer,(uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],4);
			ucCurrentCoinIndex=dataBuffer[ui16CurrentBufferHeadIndex+4];
			if(dataBuffer[ui16CurrentBufferHeadIndex+4]==0)
			{
					//保存投币器数据到缓冲区
					MemoryCopy((uint8_t *)&ucCoinDataBuffer,(uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],sizeof(ucCoinDataBuffer));   
			}	
#ifdef DEBUG_COIN
			printf("FirstQuery\r\n");
#endif	
					return TRUE;			
		}
		if (!isFirstQueryAfterResert && (ucCurrentCoinIndex==dataBuffer[ui16CurrentBufferHeadIndex+4]))
		{
#ifdef DEBUG_COIN
			printf("no new coin\r\n");
#endif	
			return TRUE;
		}
		else
		{
			uint8_t i;
			uint8_t newCoinIndex=ucCurrentCoinIndex;
			if((!isFirstQueryAfterResert) && (ucCurrentCoinIndex!=dataBuffer[ui16CurrentBufferHeadIndex+4]))
			{
				MemoryCopy((uint8_t *)&ucCoinDataBuffer[4],(uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex+4],12);
				ucPulseOutType=PULSE_OUT_COIN;
				newCoinIndex=ucCoinDataBuffer[4];
#ifdef DEBUG_MAIN
			printf("new coin\r\n");			
#endif				
			}
#ifdef DEBUG_MAIN
			printf("CoinIndex:\r\n");
			printf("ucCurrentCoinIndex:%02x :",ucCurrentCoinIndex);
			printf("%02x %02x %02x %02x %02x\r\n",ucCoinDataBuffer[4],ucCoinDataBuffer[5],ucCoinDataBuffer[6],ucCoinDataBuffer[7],ucCoinDataBuffer[8]);
#endif	
		}
		ucCurrentCoinIndex=dataBuffer[ui16CurrentBufferHeadIndex+4];
		if (ucCoinDataBuffer[5]==0 && ucCoinDataBuffer[6]>0 )//卡币或者无法识别
		{
			return TRUE;
		}	
		currentCoinType=ucCoinDataBuffer[5];
		ucCoinType=GB;
		ucCoinOutChannel=0;
		if(currentCoinType != 0)//识别币种
		{
			if(currentCoinType==TK001A||currentCoinType==TK002A)
			{
				ucCoinOutChannel=1;
				ucCoinType=TOKEN;
			}
			else if (currentCoinType>=EU010A && currentCoinType<=EU200A)
			{
				ucCoinOutChannel=currentCoinType-8;
				ucCoinType=EU;
			}
			else if(currentCoinType>=GB010A && currentCoinType<=GB200A)
			{
				ucCoinOutChannel=currentCoinType;
				ucCoinType=GB;
			}
			else if (currentCoinType==GB010B)
			{
				ucCoinOutChannel=GB010A;
				ucCoinType=GB;
			}
			else if (currentCoinType==GB010C)
			{
				ucCoinOutChannel=GB010A;
				ucCoinType=GB;
			}
			else if (currentCoinType==GB100B)
			{
				ucCoinOutChannel=GB100A;
				ucCoinType=GB;
			}
#ifdef DEBUG_MAIN
			//ch
		printf("ch:%2d\r\n",ucCoinOutChannel);
#endif			
		}
		if(ucCoinOutChannel>=0)//准备输出脉冲
		{
			if(ucPulseOutType==PULSE_OUT_COIN)
			{
#ifdef DEBUG_MAIN
		printf("Coin in channel pulse on \r\n");
#endif		
				TypeMixCoin = ((uint8_t)ucCoinType<<4)|ucCoinOutChannel;
				AddDataToQueue(TypeMixCoin,(typQueuePoint *)&SendCoinDataBufferPoint,(uint8_t *)&SendCoinDataBuffer);
				runConfig.CoinSum += ucCoinTypeValues[6-ucCoinOutChannel];
				flash_update_runconfig();
				ucCoinOutEnable=TRUE;
				ucPulseOutType=PULSE_OUT_NA;
				ui16PulseOutTimerIndex=0;
			}
			else
			{	//空
			}
		}
		ui16CurrentBufferHeadIndex+=currentDataLength+3;
		return proccessStatus;
	}
	else{}	
	return proccessStatus;
}

void ProccessCoinUARTInBuffer()
{
	uint8_t i,proccessStatus=FALSE;
	if (CoinInBufferPoint.QueueLen>=COIN_MIN_FRAME_LEN)
	{
#ifdef DEBUG_COIN
		StartBar("Process Coin");
		printf("RX:%d\r\n",CoinInBufferPoint.QueueLen);
		for(i=0;i<CoinInBufferPoint.QueueLen;i++)
		{
			uint8_t dataValue=CoinInBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif		
		proccessStatus=ProccessDataInCoinBuffer((uint8_t *)&CoinInBuffer,0,CoinInBufferPoint.QueueLen);
		if(proccessStatus)
		{
			ucQueryCoinNoResponseCount=0;
		}
		ClearQueue((typQueuePoint *)&CoinInBufferPoint);
#ifdef DEBUG_COIN
		EndBar();
#endif			
	}
}

void ProccessCoinCommand()
{
	ClearQueue((typQueuePoint *)&CoinInBufferPoint);
	if(ucQueryCoinNoResponseCount<6)
	{
		ucQueryCoinNoResponseCount++;
	}
	else
	{
		ucQueryCoinNoResponseCount=0;
		ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
	}
	/*关闭接收中断*/
	usart_receive_config(COIN_USART, USART_RECEIVE_DISABLE);
	if (ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR &&ucQueryCoinNoResponseCount<1)
	{
#ifdef DEBUG_COIN
				printf("\r\nEnableCoinChannel\r\n");
#endif
			coin_uart_send_data(ucEnableCoinChannel,sizeof(ucEnableCoinChannel));
	}
	else if(ucCoinValidatorStatus==QUERY_COIN_VALIDATOR)
	{
#ifdef DEBUG_COIN
				printf("\r\nPollingCredit\r\n");
#endif
			coin_uart_send_data(ucPollingCredit,sizeof(ucPollingCredit));
	}
	else if(ucCoinValidatorStatus==DISABLE_COIN_VALIDATOR)
	{
#ifdef DEBUG_COIN
				printf("\r\nDisableCoinChannel\r\n");
#endif	
		coin_uart_send_data(ucDisableCoinChannel,sizeof(ucDisableCoinChannel));//发送失能协议
	}
	else
	{
		//空
	}
	/*延时2ms*/
	//RequestData(1);	
		/*开启接收中断*/
	usart_receive_config(COIN_USART, USART_RECEIVE_ENABLE);
}
