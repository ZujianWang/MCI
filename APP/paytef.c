#include "paytef.h"

const uint16_t ui16DefaultPaytefOverTimeCount[] = {5,6,10,10,5,5,5,5,};

uint16_t GenerateMCICommand(uint8_t commandCode)
{
	MemoryCopy((uint8_t*)&TelevendOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	TelevendOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	return sizeof(ucDefaultCommandBytes);
}
uint16_t GenerateMCIInfoCommand(uint8_t commandCode)
{
	MemoryCopy((uint8_t *)&TelevendOutBuffer[0],(uint8_t *)&ucDefaultCommandBytes[0],sizeof(ucDefaultCommandBytes));
	TelevendOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	//Version
	MemoryCopy((uint8_t *)&TelevendOutBuffer[TELEVEND_DATA_INDEX],(uint8_t *)&ucVersionValue[0],sizeof(ucVersionValue));
	return sizeof(ucDefaultCommandBytes);
}
uint16_t GenerateMCIEventCommand(uint8_t commandCode,uint8_t eventCode)
{
	MemoryCopy((uint8_t*)&TelevendOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	TelevendOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	TelevendOutBuffer[TELEVEND_DATA_INDEX]= eventCode;
	TelevendOutBuffer[TELEVEND_DATA_INDEX+2]= ucPaytefCommunicationID;
	return sizeof(ucDefaultCommandBytes);
}

uint16_t GenerateSendCoinCommand(uint8_t commandCode)
{
	uint8_t coinValue=0;
	coinValue = SendCoinDataBuffer[SendCoinDataBufferPoint.Head];
	
	MemoryCopy((uint8_t*)&TelevendOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	TelevendOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	TelevendOutBuffer[TELEVEND_DATA_INDEX]= coinValue;
	return sizeof(ucDefaultCommandBytes);
}

void SendPaytefCommand()
{
	uint16_t crcData;
	if (TelevendCommandBufferPoint.QueueLen>0)
	{
		uint16_t i=0;
		uint16_t head= TelevendCommandBufferPoint.Head;
		for (i=head;i<TelevendCommandBufferPoint.Tail;i++)
		{
			enum PaytefStatus command = TelevendCommandBuffer[i];
			uint16_t bufferLength = 0;
#ifdef DEBUG_TELEVEND
		printf("\r\n");
#endif
			if (command == TELEVEND_CMD_RESET)
			{
				TELEVEND_LED_ON;
				if(ucCoinValidatorStatus == DISABLE_COIN_VALIDATOR)
				{
					ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
				}
				bufferLength = GenerateMCICommand(TELEVEND_CMD_RESET);
				ucPaytefResponseBytesCount=sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_TELEVEND
		printf("Send Reset command, wait ACK\r\n");
#endif
			}
			else if(command== TELEVEND_CMD_INFO)
			{
				TELEVEND_LED_OFF;
				bufferLength=GenerateMCIInfoCommand(TELEVEND_CMD_INFO);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_TELEVEND
				printf("Send MCI info, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_TIME)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_TIME);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_TELEVEND
		printf("Send Time Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_ENABLE)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_ENABLE);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_TELEVEND
		printf("Send Enable Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_KEEP_ALIVE)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_KEEP_ALIVE);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_TELEVEND
		printf("Keep Alive, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_END_SESSION)
			{			
				bufferLength = GenerateMCIEventCommand(TELEVEND_CMD_END_SESSION,PaytefEventCode);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_TELEVEND
		printf("Send End Session, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_SEND_COIN_DATA)
			{			
				bufferLength = GenerateSendCoinCommand(TELEVEND_CMD_SEND_COIN_DATA);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_TELEVEND
		printf("Send Coin Data, wait ACK\r\n");
#endif
			}
			if(bufferLength>0)
			{
				ucPaytefWaitLabel = command;
				ui16TCROverTimeCount = ui16DefaultPaytefOverTimeCount[ucPaytefWaitLabel];
				ui16TCROverTimeIndex = 0;
				crcData = GenerateCRC16Value((uint8_t*)&TelevendOutBuffer[0], bufferLength - 2);
				TelevendOutBuffer[bufferLength - 1] = (uint8_t)(crcData >> 8);
				TelevendOutBuffer[bufferLength - 2] = crcData;
				televend_uart_send_data((uint8_t *)&TelevendOutBuffer,bufferLength);
			}
		}
	}
	ClearQueue((typQueuePoint *)&TelevendCommandBufferPoint);
}


void SetMciTime(uint8_t* televendTime)
{
	uint8_t timeData[8];
	uint16_t year = televendTime[0] + 2000;
	timeData[0] = (uint8_t)(year/100);//年高位
	timeData[1] = year%100;		//年低位
	timeData[2] = televendTime[1];//月
	timeData[3] = televendTime[2];//日
	timeData[4] = 1;
	timeData[5] = televendTime[3];//时
	timeData[6] = televendTime[4];//分
	timeData[7] = televendTime[5];//秒
	RTC_Set(timeData);	
#ifdef DEBUG_MAIN
	printf("Time：%02d%02d/%02d/%02d.%02d:%02d:%02d\r\n",timeData[0],timeData[1],timeData[2],timeData[3],timeData[5],timeData[6],timeData[7]);
#endif	
}

void SetPaytefLayoutMessage(uint8_t* buffer)
{
	uint8_t i=0,j=0;
	ucLayoutBottonCount = buffer[i++];
	for(j=0;j<ucLayoutBottonCount;j++)
	{
		ui16LayoutPrice[j]=((uint16_t)buffer[i++]<<8);
		ui16LayoutPrice[j]+=buffer[i++];
	}
#ifdef DEBUG_MAIN
	printf("ucLayoutBottonCount：%d\r\n",ucLayoutBottonCount);
	printf("ui16LayoutPrice：");
	for(j=0;j<ucLayoutBottonCount;j++) printf("%d ",ui16LayoutPrice[j]);
	printf("\r\n");
#endif
}

uint16_t FindPaytefInBufferDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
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

			ui16CRCValue = ((uint16_t)dataBuffer[crcValueIndex+1]) << 8;
			ui16CRCValue += dataBuffer[crcValueIndex];
//			if(TRUE || ui16CRCValue== GenerateCRC16Value((uint8_t *)&dataBuffer[startIndex],currentDataLength))
			if(ui16CRCValue== GenerateCRC16Value((uint8_t *)&dataBuffer[startIndex],currentDataLength))
			{
				*ui16CurrentBufferHeadIndex=startIndex;
				//协议长度等于上述长度加上校验字节长度
        finalDataLength=currentDataLength+2;
				
				if (dataBuffer[startIndex+ TELEVEND_COMMAND_INDEX]==ucPaytefWaitLabel)
				{
					return finalDataLength;
				}
				else//回复码与等待码不一致
				{	
#ifdef DEBUG_TELEVEND
		printf("check  error\r\n");
#endif						
				}
			}
			else
			{
#ifdef DEBUG_TELEVEND
		printf("check crc error\r\n");
#endif				
				return 0;
			}
			currentIndex+=currentDataLength+2;
		}
		else
		{
			//帧头错误，不做后续处理	
		}
		currentIndex+=1;
	} while (currentIndex<bufferLength);	
	return finalDataLength;
}

void ResetPaytefUnit()
{
	ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
	PaytefEventCode = Event_IDLE;
	
	ucBottonID=0;
	ucBottonPluse=0;	
	ui16BottonPrice=0;	
	ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;
	ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
	
	RELAY_CONTROL_OFF;
	ucRelayOutputStatus=FALSE;
	
	if(ucPaytefWaitLabel != TELEVEND_CMD_RESET)
	{
#ifdef DEBUG_TELEVEND
		printf("Start to send Reset Command\r\n");
#endif
	}	
	ucPaytefWaitLabel = TELEVEND_CMD_RESET;	
	
	ui16TCROverTimeCount = ui16DefaultPaytefOverTimeCount[TELEVEND_CMD_RESET];
	ui16TCROverTimeIndex = 0;
	MemorySet((uint8_t *)&TelevendCommandBuffer,0x0,sizeof(TelevendCommandBuffer));
	ui16StartToWaitPulse = 0;	
}

uint8_t ProcessWaitPulses()
{
	uint8_t ucCommand;
	uint8_t waitPulseStop = FALSE;
	if (ui16StartToWaitPulse >= ui16AdBlueFlowDelayCount)
	{
		waitPulseStop = TRUE;
		ADBLUE_LED_OFF;
#ifdef DEBUG
		printf("Normal Mode Wait Pulse Overtime, Reset AdBlue Status and Wait Keep Alive! \r\n");
#endif
	}
	else if (ucBottonPluse == 0)
	{
		waitPulseStop = TRUE;
		ADBLUE_LED_OFF;
#ifdef DEBUG
		printf("Normal Mode Pulse Finish, Reset AdBlue Status and Wait Keep Alive! \r\n");
#endif
	}
	if(waitPulseStop)
	{
		ui16StartToWaitPulse = 0;
		ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;

		ucCommand = TELEVEND_CMD_ENABLE;
	}
	else//继续等待脉冲
	{
#ifdef DEBUG_MAIN
		printf("Wait Pulse, Normal Mode\r\n");
#endif
		ucCommand = TELEVEND_CMD_KEEP_ALIVE;
	}
	return ucCommand;
}
uint8_t ProcessKeepAliveStatus()
{
	uint8_t ucCommand;
	if (ui16StartToWaitPulse > 0)
	{
		ucCommand = ProcessWaitPulses();
	}
	//20241115 取消投币通过paytef/nayax上传，改为使用4G上传	
//	else if(SendCoinDataBufferPoint.QueueLen > 0)
//	{
//		ucCommand = TELEVEND_CMD_SEND_COIN_DATA;
//	}
	else
	{
		ucCommand = TELEVEND_CMD_KEEP_ALIVE;		
	}
	return ucCommand;
}

uint8_t ProcessEventCode(uint16_t startIndex,uint16_t currentDataLength)
{
	uint8_t ucCommand=0;
	uint8_t temp=0;
#ifdef DEBUG_MAIN
	printf("EventCode:%02x  ",PaytefEventCode);
#endif
	if(PaytefEventCode == Event_Botton)
	{
		ucBottonID=TelevendInBuffer[startIndex+1];
		ucBottonPluse=TelevendInBuffer[startIndex+3];
		ui16BottonPrice=(uint16_t)(TelevendInBuffer[startIndex+4]<<8);
		ui16BottonPrice+=TelevendInBuffer[startIndex+5];
#ifdef DEBUG_MAIN
		printf("BottonID:%02x  BottonPrice:%04d  BottonPluse:%03d\r\n",ucBottonID,ui16BottonPrice,ucBottonPluse);
		printf("Card channel pulse on \r\n");
#endif	
		//处理脉冲
		ProcessCardTransaction(ui16BottonPrice);	
		fwdgt_counter_reload();
		
		temp = (ucBottonID<<4)|(uint8_t)((ui16BottonPrice>>8)&0xF);
		AddDataToQueue(temp,(typQueuePoint *)&TelevendRecordBufferPoint,(uint8_t *)&TelevendRecordBuffer[0]);		
		temp = (uint8_t)(ui16BottonPrice&0xFF);
		TelevendRecordBuffer[1][TelevendRecordBufferPoint.Tail-1] = temp;
		
		runConfig.CardSum += ui16BottonPrice;
		flash_update_runconfig();
		
		ui16StartToWaitPulse = 1;
		ucPulseOutType=PULSE_OUT_CARD;
		ucCommand=TELEVEND_CMD_END_SESSION;
		ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;	
	}
	else
	{
		ucCommand=TELEVEND_CMD_KEEP_ALIVE;
		ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;				
#ifdef DEBUG_TELEVEND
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
	
	if(TelevendInBufferPoint.QueueLen>=ucPaytefResponseBytesCount)
	{
#ifdef DEBUG_TELEVEND
		printf("\r\nRX:%d\t",TelevendInBufferPoint.QueueLen);
		for(i=0;i<TelevendInBufferPoint.QueueLen;i++)
		{
			uint8_t dataValue=TelevendInBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif
		currentDataLength=FindPaytefInBufferDataHead((uint8_t *)&TelevendInBuffer,0,TelevendInBufferPoint.QueueLen,(uint16_t *)&ui16CurrentBufferHeadIndex);
		if(currentDataLength>0)
		{
			ucCommandCode=TelevendInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_COMMAND_INDEX];
			ucResponseCode = TelevendInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_COMMAND_INDEX+1];
#ifdef DEBUG_TELEVEND
			printf("Command Code:%d\r\n",ucCommandCode);
			printf("Reply ACK Code:%d\r\n",ucResponseCode);
#endif	
			proccessStatus = (ucCommandCode==ucResponseCode);
		}
	}
	if(proccessStatus==TRUE)
	{
		if (ucPaytefWaitLabel== TELEVEND_CMD_RESET)
		{
			ucCommand= TELEVEND_CMD_INFO;
			ucPaytefWaitLabel= TELEVEND_CMD_IDLE;
			ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_TELEVEND
			printf("Find Reset ACK\r\n");
#endif			
		}
		else if (ucPaytefWaitLabel== TELEVEND_CMD_INFO)
		{
			ucCommand= TELEVEND_CMD_TIME;
			ucPaytefWaitLabel= TELEVEND_CMD_IDLE;
			ucTelevendCommandWaitIndex= TELEVEND_CMD_DELAY;
			SetPaytefLayoutMessage((uint8_t *)&TelevendInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_DATA_INDEX]);
#ifdef DEBUG_TELEVEND
			printf("Find Info ACK\r\n");
#endif				
			//上传最新Layout信息
			AddDataToQueue(Server_TelevendInfo,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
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
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_TIME)
		{
			ucCommand = TELEVEND_CMD_ENABLE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;
			//设置时间:
			SetMciTime((uint8_t *)&TelevendInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_DATA_INDEX]);
#ifdef DEBUG_TELEVEND
			printf("Find Time Data\r\n");
#endif
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_ENABLE)
		{
			ucCommand = TELEVEND_CMD_KEEP_ALIVE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_TELEVEND
			printf("Find Enable ACK\r\n");
#endif
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_KEEP_ALIVE)
		{
			uint8_t CurrentCommunicationID=0;
			PaytefEventCode = TelevendInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX];
			CurrentCommunicationID=TelevendInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX+2];
			
			if (PaytefEventCode == Event_IDLE || (_Bool)ui16StartToWaitPulse)//无事件应答				//重复发送KEEP_ALIVE命令--或者等待脉冲
			{
				ucCommand=ProcessKeepAliveStatus();
				ucTelevendCommandWaitIndex = 0;				
				ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
#ifdef DEBUG_TELEVEND
				printf("Find Keep Alive ACK\r\n");
#endif
			}
			else if((uint8_t)(ucPaytefCommunicationID+1) == CurrentCommunicationID && !ui16StartToWaitPulse)
			{	
#ifdef DEBUG_TELEVEND
				printf("ui16PaytefCommunicationID:%02x\r\n",ucPaytefCommunicationID);
				printf("CurrentCommunicationID:%02x\r\n",CurrentCommunicationID);
#endif					
				ucCoinValidatorStatus=DISABLE_COIN_VALIDATOR;
				ucCommand = ProcessEventCode(ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX, currentDataLength);
				ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
				ucPaytefCommunicationID++;
			}
			else if(ucPaytefCommunicationID == CurrentCommunicationID)//该任务已经处理，直接发送ack  
			{
				ucCommand=TELEVEND_CMD_END_SESSION;
				ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_TELEVEND
				printf("Resend Event Return\r\n");
#endif
			}
			else//丢包过多
			{
				ucCommand=TELEVEND_CMD_KEEP_ALIVE;
				ucPaytefCommunicationID=TelevendInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX+2]-1;
				ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
				ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_TELEVEND
				printf("loss a lot of Event\r\n");
#endif
			}
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_END_SESSION)
		{
			ucCommand=TELEVEND_CMD_KEEP_ALIVE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;				
			
			if(PaytefEventCode == Event_Botton)
			{
				ucBottonID=0;
				ui16BottonPrice=0;
				PaytefEventCode = Event_IDLE;
			}
#ifdef DEBUG_TELEVEND
			printf("Find End Session ACK\r\n");
#endif
		}
		else if(ucPaytefWaitLabel == TELEVEND_CMD_SEND_COIN_DATA)
		{
			ucCommand=TELEVEND_CMD_KEEP_ALIVE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucTelevendCommandWaitIndex = TELEVEND_CMD_DELAY;
			SendCoinDataBufferPoint.Head++;
			SendCoinDataBufferPoint.QueueLen--;
			if(SendCoinDataBufferPoint.Head == SendCoinDataBufferPoint.Tail)
			{
				SendCoinDataBufferPoint.Head = 0;
				SendCoinDataBufferPoint.Tail = 0;
				SendCoinDataBufferPoint.QueueLen = 0;
			}
		}
		if(ucCommand!= TELEVEND_CMD_IDLE)
		{
			AddDataToQueue(ucCommand,(typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
		}
	}
	if(proccessStatus==TRUE)
	{
		ui16TCROverTimeIndex = 0;
		ClearQueue((typQueuePoint*)&TelevendInBufferPoint);
	}
	if(proccessStatus==FALSE)
	{
		ui16TCROverTimeIndex++;
		if (ui16TCROverTimeIndex >= ui16TCROverTimeCount)
		{
			ClearQueue((typQueuePoint*)&TelevendCommandBufferPoint);
			ClearQueue((typQueuePoint*)&TelevendInBufferPoint);
#ifdef DEBUG_TELEVEND
			printf("No response for process: 0x%02x\r\n",ucPaytefWaitLabel);
			printf("OverTime,go to reset! \r\n");
#endif	
			//超时重新开始
			ResetPaytefUnit();
		}
	}	
}

