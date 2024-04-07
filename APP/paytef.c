#include "paytef.h"

const uint8_t ucVersionString[]={Version_1_Value,Version_2_Value,Version_3_Value};
const uint16_t ui16DefaultNayaxOverTimeCount[] = {5,6,40,40,5,5,5,};

uint16_t GenerateMCICommand(uint8_t commandCode)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	PaytefOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	return sizeof(ucDefaultCommandBytes);
}
uint16_t GenerateMCIInfoCommand(uint8_t commandCode)
{
	MemoryCopy((uint8_t *)&PaytefOutBuffer[0],(uint8_t *)&ucDefaultCommandBytes[0],sizeof(ucDefaultCommandBytes));
	PaytefOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	//Version
	MemoryCopy((uint8_t *)&PaytefOutBuffer[TELEVEND_DATA_INDEX],(uint8_t *)&ucVersionString[0],sizeof(ucVersionString));
	return sizeof(ucDefaultCommandBytes);
}
uint16_t GenerateMCIEventCommand(uint8_t commandCode,uint8_t eventCode)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	PaytefOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	PaytefOutBuffer[TELEVEND_DATA_INDEX]= eventCode;
	PaytefOutBuffer[TELEVEND_DATA_INDEX+2]= ui16PaytefCommunicationID;
	return sizeof(ucDefaultCommandBytes);
}
void SendPaytefCommand()
{
	uint16_t crcData;
	if (PaytefCommandBufferPoint.QueueLen>0)
	{
		uint16_t i=0;
		uint16_t head= PaytefCommandBufferPoint.Head;
		for (i=head;i<PaytefCommandBufferPoint.Tail;i++)
		{
			enum PaytefStatus command = PaytefCommandBuffer[i];
			uint16_t bufferLength = 0;
			if (command == TELEVEND_CMD_RESET)
			{
				gpio_bit_reset(GPIOC, GPIO_PIN_2);
				bufferLength = GenerateMCICommand(TELEVEND_CMD_RESET);
#ifdef PAYTEF_DEBUG
		printf("Send Reset command, wait ACK\r\n");
#endif
			}
			else if(command== TELEVEND_CMD_INFO)
			{
				gpio_bit_set(GPIOC, GPIO_PIN_2);
				bufferLength=GenerateMCIInfoCommand(TELEVEND_CMD_INFO);
#ifdef PAYTEF_DEBUG
				printf("Send MCI info, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_TIME)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_TIME);
#ifdef PAYTEF_DEBUG
		printf("Send Time Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_ENABLE)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_ENABLE);
#ifdef PAYTEF_DEBUG
		printf("Send Enable Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_KEEP_ALIVE)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_KEEP_ALIVE);
#ifdef PAYTEF_DEBUG
		printf("Keep Alive, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_EVENT_ACK)
			{			
				bufferLength = GenerateMCIEventCommand(TELEVEND_CMD_EVENT_ACK,PaytefEventCode);
#ifdef PAYTEF_DEBUG
		printf("Send Event Return, wait ACK\r\n");
#endif
			}
			if(bufferLength>0)
			{
				uint8_t j;
				ucNayaxWaitLabel = command;
				ui16TCROverTimeCount = ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex = 0;
				crcData = GenerateCRC16Value((uint8_t*)&PaytefOutBuffer[0], bufferLength - 2);
				PaytefOutBuffer[bufferLength - 2] = (uint8_t)(crcData >> 8);
				PaytefOutBuffer[bufferLength - 1] = crcData;
#ifdef PAYTEF_DEBUG
		printf("TX:%d\t",bufferLength);
		for(j=0;j<bufferLength;j++)
		{
			uint8_t dataValue=PaytefOutBuffer[j];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif				
				paytef_uart_send_data((uint8_t *)&PaytefOutBuffer,bufferLength);
			}
		}
	}
	ClearQueue((typQueuePoint *)&PaytefCommandBufferPoint);
}


uint16_t FindNayaxInBufferDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint16_t currentDataLength,ui16CRCValue,crcValueIndex;
	uint16_t startIndex=bufferIndex;
	uint16_t currentIndex=bufferIndex;
	uint8_t isSourceByteCorrect=FALSE;
	uint16_t finalDataLength=0;
	
	currentDataLength=0;
	do 
	{
		startIndex=currentIndex;
		isSourceByteCorrect = (dataBuffer[startIndex] == TELEVEND_HEADER && dataBuffer[startIndex+1] == TELEVEND_HEADER);

		if (isSourceByteCorrect)
		{
			currentDataLength=((uint16_t)dataBuffer[startIndex +2])<<8;
			//帧头长度+数据字节长度+数据长度（不包含校验位长度）
			currentDataLength+=dataBuffer[startIndex +3] + 2;
			crcValueIndex= startIndex +currentDataLength;

			//长度不足，退出程序，继续等待
			if (bufferLength<crcValueIndex+2)
			{
				return 0;
			}

			ui16CRCValue = ((uint16_t)dataBuffer[crcValueIndex]) << 8;
			ui16CRCValue += dataBuffer[crcValueIndex+1];
			if(TRUE || ui16CRCValue== GenerateCRC16Value((uint8_t *)&dataBuffer[startIndex],currentDataLength))
			{
				*ui16CurrentBufferHeadIndex=startIndex;
				//协议长度等于上述长度加上校验字节长度
        finalDataLength=currentDataLength+2;
				return finalDataLength;
			}
			else
			{
#ifdef PAYTEF_DEBUG
		printf("check crc error\r\n");
#endif				
				return 0;
			}
		}
		else
		{
			//帧头错误，不做后续处理	
		}
		currentIndex+=1;
	} while (currentIndex<bufferLength);	
	return finalDataLength;
}

void ResetNayaxUnit()
{
	ucNayaxCommandWaitIndex=TELEVEND_CMD_DELAY;
	ucNayaxResponseBytesCount = sizeof(ucDefaultCommandBytes);
	ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
	PaytefEventCode=Event_IDLE;
	if(ucNayaxWaitLabel!= TELEVEND_CMD_RESET)
	{
#ifdef PAYTEF_DEBUG
		printf("Start to send Reset Command\r\n");
#endif
	}	
	ucNayaxWaitLabel= TELEVEND_CMD_RESET;	
	
	ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[TELEVEND_CMD_RESET];
	ui16TCROverTimeIndex=0;
//	ucNayaxAfterCoinDelay=0;
//	
	MemorySet((uint8_t *)&PaytefCommandBuffer,0,sizeof(PaytefCommandBuffer));
//	ui16StartToWaitPulse = 0;
}

void ResetAdBlueStatus()
{
////	//V3.4.5 ResetAdBlueStatus???????????
////	//20170513: ??ResetAdBlueStatus?,???????,?????
////	//20180123:???????????????
////	if (ucCheckMagCardStatus>=WAIT_LOC_CARD_CHECK && ucCheckMagCardStatus<=CHECK_RMT_CARD_PASS)
////	{
////		return;
////	}

////	if (ucCheckMagCardStatus==MAG_CARD_ADBLUE_DELAY && (ucPulseOutType==PULSE_OUT_MAG_CARD || ucPulseOutType==PULSE_OUT_MAG_CARD_ADBLUE) && ui16MagCardAdBlueDelayCount>0)
////	{
////		return;
////	}
////	//?????
////	touchlessCardInBufferPoint.Len=TOUCHLESS_CARD_IN_BUFFER_LENGTH;

////	ucCheckMagCardStatus=NOT_PROCESS_MAG_CARD;
////	ucCheckMagCardError=NO_CARD_FAIL;

////	ui16MagCardAdBlueDelayCount=0;
////	ucMultiPulseAdBlueLEDDelay=0;

////	ucPulseOutType=PULSE_OUT_NA;
////	COIN_CHANNEL  &=~ucCoinTypePins[0];
////	RELAY_CONTROL_OFF;
////	ucRelayOutputStatus=FALSE;

////	ui16CurrentAdBlueLtrPulses=0;
////	
////	ucCoinOutChannel=0;
////	ucCoinOutEnable=FALSE;
////	//20170511:?????????
////	ui16PulseOutTimerIndex=0xFF;
////  FLOW_LED_OFF;
////        
////	 //20170527: ??Adblue????/????

////	ucNewAdBlueButtonIndex=0;

////	ucAdBlueLEDOn=FALSE;
////	ucAdBlueLEDToggle=TRUE;
////	ucTouchlessCardLEDOn=FALSE;
////	ucTouchlessCardLEDToggle=FALSE;

////	outputPulse=FALSE;
////	//20190217:????????
////	//20200102: ?????? 
////	//????,????????
////	//20200208: ?????????????,????????
////	ui16TouchlessCardValue=runConfig.ui16NormalTouchlessCardValue;
////	//ui16TouchlessCardValue=adBlueConfig.ui16AdBlueLtrCoinValue[0];

////	ui16CashValue=0;
////	ui16StartToWaitPulse = 0;
////	ucSessionStatus = 0;
////	//ucCardStatus = 0;

////	ucCoinOutputStatus = FALSE;
////	ucTransactionType = 0;
}



void SetMciTime(uint8_t* televendTime)
{
	uint8_t timeData[8];
	uint16_t year = televendTime[0] + 2000;
	timeData[0] = (uint8_t)(year >> 8);//年高位
	timeData[1] = (uint8_t)year;		//年低位
	timeData[2] = televendTime[1];//月
	timeData[3] = televendTime[2];//日
	timeData[4] = 1;
	timeData[5] = televendTime[3];//时
	timeData[6] = televendTime[4];//分
	timeData[7] = televendTime[5];//秒
//UpdatePcbRTC((uchar*)&timeData[0]);	
	
#ifdef PAYTEF_DEBUG
	printf("Time：%04d/%02d/%02d.%02d:%02d:%02d\r\n",year,timeData[2],timeData[3],timeData[5],timeData[6],timeData[7]);
#endif	
	
}
uint8_t ProcessEventCode(uint16_t startIndex,uint16_t currentDataLength)
{
	uint8_t ucCommand=0;
#ifdef PAYTEF_DEBUG
	printf("PaytefEventCode:%02x\r\n",PaytefEventCode);
#endif
	if(PaytefEventCode == Event_Botton)
	{
		ucCommand=TELEVEND_CMD_EVENT_ACK;
		ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;	
		ucBottonID=PaytefInBuffer[startIndex+1];
		if(ucBottonID == 1)
		{
			ui16PulseOutTimerCount = 2;
		}
		else if(ucBottonID == 2)
		{
			ui16PulseOutTimerCount = 3;
		}
		else if(ucBottonID == 3)
		{
			ui16PulseOutTimerCount = 4;
		}
		else
		{
			ui16PulseOutTimerCount = 5;
		}
				
		//处理脉冲
		ucCoinOutChannel=1;		
		ucCoinOutEnable=TRUE;
		ucPulseOutType=PULSE_OUT_CARD;
		ui16PulseOutTimerIndex=0;
#ifdef PAYTEF_DEBUG
	printf("Find botton code：%02x\r\n",ucBottonID);
	printf("Card channel pulse on \r\n");
#endif		
	}
	else
	{
		ucCommand=TELEVEND_CMD_KEEP_ALIVE;
		ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;				
#ifdef PAYTEF_DEBUG
	printf("Find undefined event code!\r\n");
#endif		
	}
	return ucCommand;
}
void ProccessPaytefUARTInBuffer()
{
	uint8_t i=0;
	uint16_t Length=0;
	uint8_t ucCommand= TELEVEND_CMD_IDLE;

	uint8_t proccessStatus=FALSE;
	uint16_t ui16CurrentBufferHeadIndex=0;
	uint16_t currentDataLength;	
	uint8_t ucCommandCode,ucResponseCode;
	
	if(PaytefInBufferPoint.QueueLen>=ucNayaxResponseBytesCount)
	{
#ifdef PAYTEF_DEBUG
		printf("RX:%d\t",PaytefInBufferPoint.QueueLen);
		for(i=0;i<PaytefInBufferPoint.QueueLen;i++)
		{
			uint8_t dataValue=PaytefInBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif
		currentDataLength=FindNayaxInBufferDataHead((uint8_t *)&PaytefInBuffer,0,PaytefInBufferPoint.QueueLen,(uint16_t *)&ui16CurrentBufferHeadIndex);
		if(currentDataLength>0)
		{
			ucCommandCode=PaytefInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_COMMAND_INDEX];
			ucResponseCode = PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_COMMAND_INDEX+1];
#ifdef PAYTEF_DEBUG
		printf("Command Code:%d\r\n",ucCommandCode);
		printf("Reply ACK Code:%d\r\n",ucResponseCode);
#endif	
			proccessStatus = (ucCommandCode==ucResponseCode);
		}
	}
	if(proccessStatus==TRUE)
	{
		if (ucNayaxWaitLabel== TELEVEND_CMD_RESET)
		{
			if(ucCommandCode == TELEVEND_CMD_RESET)
			{
//			ResetCoinBuffer(TRUE);
				ucCommand= TELEVEND_CMD_INFO;
				ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
				//立即发送
				ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef PAYTEF_DEBUG
			printf("Find Reset ACK\r\n");
#endif	
			}			
		}
		else if (ucNayaxWaitLabel== TELEVEND_CMD_INFO)
		{
			if(ucCommandCode == TELEVEND_CMD_INFO)
			{
				ucNayaxCommandWaitIndex= TELEVEND_CMD_DELAY;
				ucCommand= TELEVEND_CMD_TIME;
				ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
#ifdef PAYTEF_DEBUG
			printf("Find Info ACK\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel== TELEVEND_CMD_TIME)
		{
			if(ucCommandCode == TELEVEND_CMD_TIME)
			{
				ucNayaxCommandWaitIndex= TELEVEND_CMD_DELAY;
				ucCommand= TELEVEND_CMD_ENABLE;
				ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
				//设置时间:
				SetMciTime((uint8_t *)&PaytefInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_DATA_INDEX]);
#ifdef PAYTEF_DEBUG
			printf("Find Time Data\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_ENABLE)
		{
			if(ucCommandCode == TELEVEND_CMD_ENABLE)
			{
				ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
				ucCommand = TELEVEND_CMD_KEEP_ALIVE;
				ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
#ifdef PAYTEF_DEBUG
				printf("Find Enable ACK\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_KEEP_ALIVE)
		{
			if(ucCommandCode == TELEVEND_CMD_KEEP_ALIVE)
			{
				uint8_t CurrentCommunicationID=0;
				PaytefEventCode = PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX];
				CurrentCommunicationID=PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX+2];
				//无事件应答
				if (PaytefEventCode == Event_IDLE)
				{
					ucCommand=TELEVEND_CMD_KEEP_ALIVE;
					//重复发送KEEP_ALIVE命令--等待命令
					ucNayaxCommandWaitIndex = 0;				
					ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
#ifdef PAYTEF_DEBUG
		printf("Find Keep Alive ACK\r\n");
#endif
				}
				else if((uint8_t)(ui16PaytefCommunicationID+1) == CurrentCommunicationID)
				{
#ifdef PAYTEF_DEBUG
	printf("ui16PaytefCommunicationID:%02x\r\n",ui16PaytefCommunicationID);
	printf("CurrentCommunicationID:%02x\r\n",CurrentCommunicationID);
#endif					
					ucCommand = ProcessEventCode(ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX, currentDataLength);
					ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
					ui16PaytefCommunicationID++;
				}
				else if(ui16PaytefCommunicationID == CurrentCommunicationID)//该任务已经处理，直接发送ack  
				{
					ucCommand=TELEVEND_CMD_EVENT_ACK;
					ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef PAYTEF_DEBUG
		printf("Resend Event Return\r\n");
#endif						
				}
				else//丢包过多
				{
#ifdef PAYTEF_DEBUG
		printf("loss a lot of Event\r\n");
#endif	
					ucCommand=TELEVEND_CMD_KEEP_ALIVE;
					ui16PaytefCommunicationID=PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX+2]-1;
					ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
					ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
				}
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_EVENT_ACK)
		{
			if(ucCommandCode == TELEVEND_CMD_KEEP_ALIVE)
			{
				ucCommand=TELEVEND_CMD_KEEP_ALIVE;
				ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;				
				ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
				PaytefEventCode = Event_IDLE;
				ucBottonID=0;
#ifdef PAYTEF_DEBUG
			printf("Find Event ACK\r\n");
#endif
			}
		}
		if(ucCommand!= TELEVEND_CMD_IDLE)
		{
			AddDataToQueue(ucCommand, (typQueuePoint *)&PaytefCommandBufferPoint,(uint8_t *)&PaytefCommandBuffer);
		}
	}
	if(proccessStatus==TRUE)
	{
		ui16TCROverTimeIndex = 0;
		ClearQueue((typQueuePoint*)&PaytefInBufferPoint);
	}
	if(proccessStatus==FALSE)
	{
		ui16TCROverTimeIndex++;
		if (ui16TCROverTimeIndex >= ui16TCROverTimeCount)
		{
			ClearQueue((typQueuePoint*)&PaytefCommandBufferPoint);
			ClearQueue((typQueuePoint*)&PaytefInBufferPoint);
#ifdef PAYTEF_DEBUG
		printf("No response for process: 0x%02x\r\n",ucNayaxWaitLabel);
		printf("OverTime,go to reset! \r\n");
#endif	
			//超时重新开始
//			ResetAdBlueStatus();
			ResetNayaxUnit();
		}
	}	
}

