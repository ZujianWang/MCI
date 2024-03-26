#include "coin.h"

uint8_t GenerateCoinPackageCheckSum(uint8_t *dataBuffer,uint8_t bufferLength)
{
	uint8_t i=0;
	uint8_t sum=0;
	for (i=0;i<bufferLength;i++)
	{
		sum+=dataBuffer[i];
	}
	return (uint8_t)(0x100-sum);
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
			if (dataBuffer[i+1]==COIN_FRAME_HEADER2)
			{
				if (CheckCoinPackageValid((uint8_t *)&dataBuffer[i],bufferLength))
				{
#ifdef COIN_DEBUG
				printf("QUERY_COIN_RETURN：");
#endif
					*ui16CurrentBufferHeadIndex=i;
					return QUERY_COIN_RETURN;
				}
			}
			else if(dataBuffer[i+1]==COIN_FRAME_HEADER2_COMMAND || dataBuffer[i+1]==COIN_FRAME_HEADER5_COMMAND)
			{
#ifdef COIN_DEBUG
				printf("COMMAND_COIN_RETURN：");
#endif
				*ui16CurrentBufferHeadIndex=i;
				return COMMAND_COIN_RETURN;
			}
		}
		else if (ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR)
		{
			if (dataBuffer[i]==COIN_FRAME_HEADER3 && dataBuffer[i+2]==COIN_FRAME_HEADER1)			
			{
				if(dataBuffer[i+1]==COIN_FRAME_HEADER3 && dataBuffer[i+3]==0xE7)
				{
					if(dataBuffer[i+4]==0x00)
					{
#ifdef COIN_DEBUG
				printf("PCL_COMMAND_DISABLED：");
#endif
						ucPCLCommandStatus=PCL_COMMAND_DISABLED;
            TIM1_DelayMs(10);
						coin_uart_send_data(ucDefaultCoinChannelReply,sizeof(ucDefaultCoinChannelReply));
						return COMMAND_PCL_RETURN;
					}
					else if(dataBuffer[i+4]==0xFF)
					{
#ifdef COIN_DEBUG
				printf("PCL_COMMAND_ENABLED：");
#endif
						ucPCLCommandStatus=PCL_COMMAND_ENABLED;
            TIM1_DelayMs(10);
						coin_uart_send_data(ucDefaultCoinChannelReply,sizeof(ucDefaultCoinChannelReply));
						return COMMAND_PCL_RETURN;
					}
				}
				else if(dataBuffer[i+1]==COIN_FRAME_HEADER2_COMMAND && dataBuffer[i+3]==0xE5)
				{
#ifdef COIN_DEBUG
				printf("PCL_COMMAND_QUERY：");
#endif
					ucPCLCommandStatus=PCL_COMMAND_QUERY;
					return COMMAND_PCL_RETURN;
				}
			}
		}
		i++;
	} 
	while (i<bufferLength-1);
	*ui16CurrentBufferHeadIndex=i+2;
#ifdef COIN_DEBUG
				printf("UNKNOW_COIN_RETURN：");
#endif
	return UNKNOW_COIN_RETURN;
}

uint8_t ProccessDataInCoinBuffer(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength)
{
	char ucStr[15];
	enum ProcessStatus proccessStatus;
	uint16_t ui16CurrentBufferHeadIndex=bufferIndex;
	uint16_t currentDataLength=0;
	uint8_t currentCoinType;
	
	proccessStatus=COMMAND_COIN_RETURN;
#ifdef COIN_DEBUG
				printf("PROCESS_DATA：");
#endif
	proccessStatus=FindCoinInBufferDataHead((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],ui16CurrentBufferHeadIndex,bufferLength,(uint16_t *)&ui16CurrentBufferHeadIndex);
	
	if (proccessStatus==COMMAND_COIN_RETURN)
	{
		if (ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR)
		{
			ucCoinValidatorStatus=QUERY_COIN_VALIDATOR;
			ucTotalCardCount=0;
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
		ucCoinResponseStatus=TRUE;
		ucQueryCoinNoResponseCount=0;
	}
	else if(proccessStatus==COMMAND_PCL_RETURN)
	{
		ucQueryCoinNoResponseCount=0;
#ifdef COIN_DEBUG
			printf("pcl return \r\n");
#endif
	}
	else if(proccessStatus==QUERY_COIN_RETURN)
	{
		uint8_t isFirstQueryAfterResert;
		isFirstQueryAfterResert=(ucCoinDataBuffer[0]==0);
		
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
			printf("FirstQuery:");
			//printf(ucCoinDataBuffer);
			printf("\r\n");
#endif			
		}
		if (!isFirstQueryAfterResert && ucCurrentCoinIndex==dataBuffer[ui16CurrentBufferHeadIndex+4] && ucUnsendCardCount==0)
		{
#ifdef COIN_DEBUG
			printf("NotFirstQuery\r\n");
#endif	
			return TRUE;
		}
		else
		{
			uint8_t newCoinIndex=ucCurrentCoinIndex;
			newCoinIndex+=ucTotalCardCount;
#ifdef COIN_DEBUG
			printf("NotFirstQuery_Else:");
#endif	
			if(!isFirstQueryAfterResert)
			{
#ifdef COIN_DEBUG
			printf("NotFirst:");
#endif	
				if (ucCurrentCoinIndex!=dataBuffer[ui16CurrentBufferHeadIndex+4])
				{
					newCoinIndex++;
					if(newCoinIndex==0)
					{
						newCoinIndex=1;
					}
					MemoryCopy((uint8_t *)&ucCoinDataBuffer[5],(uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex+5],11);
					ucPulseOutType=PULSE_OUT_COIN;
				}
				else if (ucUnsendCardCount>0)//ucUnsendCardCount这个变量含义及用法？？？？
				{
					newCoinIndex++;
					if (newCoinIndex==0)
					{
						newCoinIndex=1;
					}
					ucTotalCardCount++;	
					//重新修改投币处理中的刷卡记录
					if(ucUnsendCardCount>0)
					{
						ucUnsendCardCount--;
					}
					ui16CurrentBufferHeadIndex+=currentDataLength+3;
					return TRUE;

					//重新定义刷卡数据
					ucCoinDataBuffer[5]=0x01;
					ucCoinDataBuffer[6]=0x00;
					MemorySet((uint8_t *)&ucCoinDataBuffer[7],0xFF,8);
				}
			}
			ucCoinDataBuffer[4]=newCoinIndex;
			ucCoinDataBuffer[15]=GenerateCoinPackageCheckSum((uint8_t *)&ucCoinDataBuffer[0],15);
			if(isFirstQueryAfterResert)
			{
#ifdef COIN_DEBUG
			printf("First:");
#endif	
				return TRUE;
			}
#ifdef DEBUG
			//coinIndex待理解
			printf("CoinIndex:\r\n");
			printf("newCoinIndex:%2d\t",newCoinIndex);
			printf("%02d%02d%02d%02d\r\n",ucCurrentCoinIndex,ucCoinDataBuffer[4],ucCoinDataBuffer[5],ucCoinDataBuffer[6]);			
#endif	
		}
		ucCurrentCoinIndex=dataBuffer[ui16CurrentBufferHeadIndex+4];
		if (ucCoinDataBuffer[5]==0 && ucCoinDataBuffer[6]>0 )
		{
			return TRUE;
		}	
		currentCoinType=ucCoinDataBuffer[5];
		ucCoinOutChannel=0;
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
		if(ucCoinOutChannel>0)
		{
			if(ucPulseOutType==PULSE_OUT_COIN)
			{
				if (ucNayaxWaitLabel>=TELEVEND_CMD_KEEP_ALIVE)
				{
					uint8_t coinValue=0;
					//投币后，发送数据到Nayax设备
					//投币直接输出脉冲
					if (ucCoinOutChannel==1)
					{
						coinValue=0;				
					}
					else
					{
						coinValue=ucNayaxCoinValues[ucCoinOutChannel-2];
					}
					//投币数据进入投币缓冲区保存
					AddDataToQueue(coinValue, (typQueuePoint *)&ucCoinInBufferPoint,(uint8_t *)&ucCoinInBuffer);
					//当前投入是唯一硬币且没有处理硬币，可以立即发送投币数据
//					if (ucCoinInBufferPoint.QueueLen==1 && ucNayaxAfterCoinDelay==0)
//					{
//						ucNayaxCoinInterval=NAYAX_COIN_INTERNAL;
//					}
//					else
//					{
//						if (NAYAX_COIN_INTERNAL>ucNayaxAfterCoinDelay+1)
//						{
//							ucNayaxCoinInterval=NAYAX_COIN_INTERNAL-ucNayaxAfterCoinDelay-1;
//						}
//						else
//						{
//							ucNayaxCoinInterval=0;
//						}
//					}
				}
				else
				{
					if (ucCoinOutChannel>1)
					{
						nayaxConfig.ui16CoinSum+=ucNayaxCoinSumValues[ucCoinOutChannel-2];
					}
				}
#ifdef DEBUG
		printf("Coin in channel pulse on \r\n");
#endif				
				ucCoinOutEnable=TRUE;
				ucPulseOutType=PULSE_OUT_NA;
				ui16PulseOutTimerIndex=0;
				ui16PulseOutTimerCount=PULSE_OUT_TIMER_COUNT;
				ucWaitNextPulse=TRUE;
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
#ifdef COIN_DEBUG
				printf("ProccessCoinUARTInBuffer：");	
#endif
	if (CoinInBufferPoint.QueueLen>=COIN_MIN_FRAME_LEN)
	{
		ucCoinResponseStatus=ProccessDataInCoinBuffer((uint8_t *)&CoinInBuffer,0,CoinInBufferPoint.QueueLen);
		if(ucCoinResponseStatus)
		{
			ucQueryCoinNoResponseCount=0;
		}
		ClearQueue((typQueuePoint *)&CoinInBufferPoint);
	}
#ifdef COIN_DEBUG
				printf("END_PROCESS\r\n");
#endif	
}

void ProccessCoinCommand()
{
#ifdef COIN_DEBUG
				printf("ProccessCoinCommand：");
#endif
	ClearQueue((typQueuePoint *)&CoinInBufferPoint);
	if(ucQueryCoinNoResponseCount<6)
	{
		ucQueryCoinNoResponseCount++;
		ucCoinNoResponseCount++;
	}
	else
	{
		ucCoinNoResponseCount=0;
		ucQueryCoinNoResponseCount=0;
		ucPCLCommandStatus=PCL_COMMAND_UNKNOWN;
		ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
	}
	/*关闭接收中断*/
	usart_receive_config(COIN_USART, USART_RECEIVE_DISABLE);
	
	if (ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR)
	{
		if(ucQueryCoinNoResponseCount<1 && ucPCLCommandStatus==PCL_COMMAND_UNKNOWN)
		{			
#ifdef COIN_DEBUG
				printf("EnableCoinChannel\r\n");
#endif
			coin_uart_send_data(ucEnableCoinChannel,sizeof(ucEnableCoinChannel));
		}
		else if(ucPCLCommandStatus==PCL_COMMAND_QUERY)
		{
#ifdef COIN_DEBUG
				printf("PCL_COMMAND_ENABLED\r\n");
#endif
//			if(ucToSendPCLCardValue==true && ucMultiPulseCCTalkDelayIndex>=MULTI_PULSE_CCTALK_INTERVAL_COUNT)
//			{				
//				ucMultiPulseCCTalkDelayIndex=0;
//				SendMultiPulseCardValueToPCL();
//			}
//			else
			{
//				if(ucToSendPCLCardValue==true)
//				{
//					ucMultiPulseCCTalkDelayIndex++;
//				}
//				coin_uart_send_data(ucDefaultCoinBytes,sizeof(ucDefaultCoinBytes));		
				if (ucCoinNoResponseCount>=10)
				{
					ucCoinNoResponseCount=0;
					coin_uart_send_data(ucEnableCoinChannel,sizeof(ucEnableCoinChannel));
				}		
			}		
			ucPCLCommandStatus=PCL_COMMAND_ENABLED;
		}
	}
	else if(ucCoinValidatorStatus==QUERY_COIN_VALIDATOR)
	{
#ifdef COIN_DEBUG
				printf("PollingCredit\r\n");
#endif
//		if(ucToSendPCLCardValue==true && ucMultiPulseCCTalkDelayIndex>=MULTI_PULSE_CCTALK_INTERVAL_COUNT+2)
//		{
//			ucMultiPulseCCTalkDelayIndex=0;
//			SendMultiPulseCardValueToPCL();
//		}
//		else
		{
//			if(ucToSendPCLCardValue==true)
//			{
//				ucMultiPulseCCTalkDelayIndex++;
//			}
			coin_uart_send_data(ucPollingCredit,sizeof(ucPollingCredit));
		}
	}
	else if(ucCoinValidatorStatus==DISABLE_COIN_VALIDATOR)
	{
#ifdef COIN_DEBUG
				printf("DisableCoinChannel\r\n");
#endif	
//		if(ucToSendPCLCardValue==true)
//		{
//			ucMultiPulseCCTalkDelayIndex++;
//		}
		coin_uart_send_data(ucDisableCoinChannel,sizeof(ucDisableCoinChannel));//发送失能协议
	}
	else
	{
		//空
	}
	/*延时2ms*/
//	TIM1_DelayMs(1);	
		/*开启接收中断*/
	usart_receive_config(COIN_USART, USART_RECEIVE_ENABLE);
#ifdef COIN_DEBUG
				printf("\r\n");
#endif	
}
