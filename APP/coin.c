#include "coin.h"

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
	char ucStr[15];
	uint8_t  proccessStatus=FALSE;
	uint16_t ui16CurrentBufferHeadIndex=bufferIndex;
	uint16_t currentDataLength=0;
	uint8_t currentCoinType;

	proccessStatus=FindCoinInBufferDataHead((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],ui16CurrentBufferHeadIndex,bufferLength,(uint16_t *)&ui16CurrentBufferHeadIndex);
#ifdef COIN_DEBUG
		printf("proccessStatus:%02d\r\n",proccessStatus);
#endif	
	TIM1_DelayMs(2);
	if (proccessStatus==COMMAND_COIN_RETURN)
	{	
		if (ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR)
		{
			ucCoinValidatorStatus=QUERY_COIN_VALIDATOR;
#ifdef DEBUG
			printf("coin ini \r\n");
#endif
		}
		else if(ucCoinValidatorStatus==DISABLE_COIN_VALIDATOR)
		{
#ifdef DEBUG
			printf("coin disable \r\n");
#endif
		}
		ucQueryCoinNoResponseCount=0;
	}
	else if(proccessStatus==QUERY_COIN_RETURN)
	{
		uint8_t isFirstQueryAfterResert;
		isFirstQueryAfterResert=(ucCoinDataBuffer[0]==0);
#ifdef COIN_DEBUG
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
#ifdef COIN_DEBUG
			printf("FirstQuery\r\n");
#endif	
					return TRUE;			
		}
		if (!isFirstQueryAfterResert && (ucCurrentCoinIndex==dataBuffer[ui16CurrentBufferHeadIndex+4]))
		{
#ifdef COIN_DEBUG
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
#ifdef DEBUG
			printf("new coin\r\n");			
#endif				
			}
#ifdef DEBUG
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
		ucCoinOutChannel=0;
		if(currentCoinType != 0)//识别币种
		{
			if(currentCoinType==TK001A||currentCoinType==TK002A)
			{
				ucCoinOutChannel=1;
			}
			else if (currentCoinType>=EU010A && currentCoinType<=EU200A)
			{
				ucCoinOutChannel=currentCoinType-8;
			}
			else if(currentCoinType>=GB010A && currentCoinType<=GB200A)
			{
				ucCoinOutChannel=currentCoinType;
			}
			else if (currentCoinType==GB010B)
			{
				ucCoinOutChannel=GB010A;
			}
			else if (currentCoinType==GB010C)
			{
				ucCoinOutChannel=GB010A;
			}
			else if (currentCoinType==GB100B)
			{
				ucCoinOutChannel=GB100A;
			}
#ifdef DEBUG
			//ch
		printf("ch:%2d\r\n",ucCoinOutChannel);
#endif			
		}
		if(ucCoinOutChannel>=0)//准备输出脉冲
		{
			if(ucPulseOutType==PULSE_OUT_COIN)
			{
#ifdef DEBUG
		printf("Coin in channel pulse on \r\n");
#endif				
				ucCoinOutEnable=TRUE;
				ucPulseOutType=PULSE_OUT_NA;
				ui16PulseOutTimerIndex=0;
				ui16PulseOutTimerCount=PULSE_OUT_TIMER_COUNT;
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
	uint8_t i;
	uint8_t proccessStatus=FALSE;
	if (CoinInBufferPoint.QueueLen>=COIN_MIN_FRAME_LEN)
	{
#ifdef COIN_DEBUG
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
#ifdef COIN_DEBUG
				printf("EnableCoinChannel\r\n");
#endif
			coin_uart_send_data(ucEnableCoinChannel,sizeof(ucEnableCoinChannel));
	}
	else if(ucCoinValidatorStatus==QUERY_COIN_VALIDATOR)
	{
#ifdef COIN_DEBUG
				printf("PollingCredit\r\n");
#endif
			coin_uart_send_data(ucPollingCredit,sizeof(ucPollingCredit));
	}
	else if(ucCoinValidatorStatus==DISABLE_COIN_VALIDATOR)
	{
#ifdef COIN_DEBUG
				printf("DisableCoinChannel\r\n");
#endif	
		coin_uart_send_data(ucDisableCoinChannel,sizeof(ucDisableCoinChannel));//发送失能协议
	}
	else
	{
		//空
	}
	/*延时2ms*/
	//TIM1_DelayMs(1);	
		/*开启接收中断*/
	usart_receive_config(COIN_USART, USART_RECEIVE_ENABLE);
}
