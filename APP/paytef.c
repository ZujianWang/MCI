#include "paytef.h"

//uint8_t ucVersionString[]={ucVersionValue[0],ucVersionValue[1],ucVersionValue[2]};
const uint16_t ui16DefaultNayaxOverTimeCount[] = {5,6,10,10,5,5,5,5,};

/**
*@brief: 读卡器串口初始化
*@param  波特率：115200
*@retval NONE
*/
void paytef_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	
	rcu_periph_clock_enable(PAYTEF_USART_RCC);

	//PA2:RX  PA3:TX
	gpio_init(PAYTEF_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, PAYTEF_USART_TX_PIN);
	gpio_init(PAYTEF_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, PAYTEF_USART_RX_PIN);
	
	//配置PAYTEF_USART的工作参数
	usart_deinit(PAYTEF_USART);
	usart_baudrate_set(PAYTEF_USART, 115200U);        //波特率
	usart_parity_config(PAYTEF_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(PAYTEF_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(PAYTEF_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(PAYTEF_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(PAYTEF_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(PAYTEF_USART);
	
	usart_interrupt_enable(PAYTEF_USART, USART_INT_RBNE);
  nvic_irq_enable(USART1_IRQn,0,1);
}

/**
*@brief: PAYTEF_USART发送一个字节
*@param data：待发送字节
*@retval NONE
*/
void paytef_uart_send_byte(uint8_t data)
{
	usart_data_transmit(PAYTEF_USART, data);	
	while(usart_flag_get(PAYTEF_USART, USART_FLAG_TBE)==RESET);
}

/**
*@brief: PAYTEF_USART发送字符串
*@param data：待发送字符串指针
*@param datalen：待发送字符串长度
*@retval NONE
*/
void paytef_uart_send_data(const uint8_t *data,uint16_t datalen)
{
	uint8_t i = 0;
#ifdef DEBUG_PAYTEF
		printf("TX:%d\t",datalen);
		for(i=0;i<datalen;i++)
		{
			uint8_t dataValue=PaytefOutBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif
	for(i=0;i<datalen;i++)
	{
		paytef_uart_send_byte(*data++);
	}
}

//PAYTEF_USART接收中断
void USART1_IRQHandler(void)
{
	uint8_t temp;
	if(SET == usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(USART1, USART_INT_FLAG_RBNE);
		temp = usart_data_receive(USART1);
	}  
	AddDataToQueue(temp,(typQueuePoint *)&PaytefInBufferPoint,(uint8_t *)&PaytefInBuffer);	
}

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
	MemoryCopy((uint8_t *)&PaytefOutBuffer[TELEVEND_DATA_INDEX],(uint8_t *)&ucVersionValue[0],sizeof(ucVersionValue));
	return sizeof(ucDefaultCommandBytes);
}
uint16_t GenerateMCIEventCommand(uint8_t commandCode,uint8_t eventCode)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	PaytefOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	PaytefOutBuffer[TELEVEND_DATA_INDEX]= eventCode;
	PaytefOutBuffer[TELEVEND_DATA_INDEX+2]= uiPaytefCommunicationID;
	return sizeof(ucDefaultCommandBytes);
}

uint16_t GenerateSendCoinCommand(uint8_t commandCode)
{
	uint8_t coinValue=0;
	coinValue = SendCoinDataBuffer[SendCoinDataBufferPoint.Head];
	
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	PaytefOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	PaytefOutBuffer[TELEVEND_DATA_INDEX]= (uint8_t)(coinValue&0xF0);//type
	PaytefOutBuffer[TELEVEND_DATA_INDEX+1]= (uint8_t)(coinValue&0x0F);//value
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
				TELEVEND_LED_ON;
				if(ucCoinValidatorStatus == DISABLE_COIN_VALIDATOR)
				{
					ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
				}
				bufferLength = GenerateMCICommand(TELEVEND_CMD_RESET);
				ucPaytefResponseBytesCount=sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_PAYTEF
		printf("Send Reset command, wait ACK\r\n");
#endif
			}
			else if(command== TELEVEND_CMD_INFO)
			{
				TELEVEND_LED_OFF;
				bufferLength=GenerateMCIInfoCommand(TELEVEND_CMD_INFO);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_PAYTEF
				printf("Send MCI info, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_TIME)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_TIME);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_PAYTEF
		printf("Send Time Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_ENABLE)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_ENABLE);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_PAYTEF
		printf("Send Enable Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_KEEP_ALIVE)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CMD_KEEP_ALIVE);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_PAYTEF
		printf("Keep Alive, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_END_SESSION)
			{			
				bufferLength = GenerateMCIEventCommand(TELEVEND_CMD_END_SESSION,PaytefEventCode);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_PAYTEF
		printf("Send End Session, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_SEND_COIN_DATA)
			{			
				bufferLength = GenerateSendCoinCommand(TELEVEND_CMD_SEND_COIN_DATA);
				ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
#ifdef DEBUG_PAYTEF
		printf("Send Coin Data, wait ACK\r\n");
#endif
			}
			if(bufferLength>0)
			{
				ucPaytefWaitLabel = command;
				ui16TCROverTimeCount = ui16DefaultNayaxOverTimeCount[ucPaytefWaitLabel];
				ui16TCROverTimeIndex = 0;
				crcData = GenerateCRC16Value((uint8_t*)&PaytefOutBuffer[0], bufferLength - 2);
				PaytefOutBuffer[bufferLength - 1] = (uint8_t)(crcData >> 8);
				PaytefOutBuffer[bufferLength - 2] = crcData;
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

			ui16CRCValue = ((uint16_t)dataBuffer[crcValueIndex+1]) << 8;
			ui16CRCValue += dataBuffer[crcValueIndex];
			if(TRUE || ui16CRCValue== GenerateCRC16Value((uint8_t *)&dataBuffer[startIndex],currentDataLength))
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
#ifdef DEBUG_PAYTEF
		printf("check  error\r\n");
#endif						
				}
			}
			else
			{
#ifdef DEBUG_PAYTEF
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

void ResetNayaxUnit()
{
	ucBottonID=0;
	ucBottonPluse=0;	
	ui16BottonPrice=0;
	
	ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;
	ucPaytefResponseBytesCount = sizeof(ucDefaultCommandBytes);
	ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
	PaytefEventCode = Event_IDLE;
	
	RELAY_CONTROL_OFF;
	ucRelayOutputStatus=FALSE;
	
	if(ucPaytefWaitLabel != TELEVEND_CMD_RESET)
	{
#ifdef DEBUG_PAYTEF
		printf("Start to send Reset Command\r\n");
#endif
	}	
	ucPaytefWaitLabel = TELEVEND_CMD_RESET;	
	
	ui16TCROverTimeCount = ui16DefaultNayaxOverTimeCount[TELEVEND_CMD_RESET];
	ui16TCROverTimeIndex = 0;
	MemorySet((uint8_t *)&PaytefCommandBuffer,0,sizeof(PaytefCommandBuffer));
	ui16StartToWaitPulse = 0;	
}

void ResetAdBlueStatus()
{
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

void GenerateMultiPulseArray(uint16_t adBlueValue)
{
	uint8_t j,pulseIndex=0,valueIndex=0;
	uint8_t isFoundFirstPulse=FALSE;
	uint16_t usedValue=0;

	MemorySet((uint8_t *)&ucMultiChannelPulses,0,5*10);
	while(adBlueValue>0)
	{
		uint8_t value=adBlueValue/ucCoinTypeValues[valueIndex];
		uint8_t channelIndex=ucCoinTypeValueChannel[valueIndex]-2;
		pulseIndex=0;
		for (j=0;j<value;j++)
		{
			pulseIndex+=1;
			ucMultiChannelPulses[pulseIndex][channelIndex]=1;
			if(!isFoundFirstPulse)
			{
        isFoundFirstPulse=TRUE;
				ucMultiPulseIndex=pulseIndex;
				ucMultipulseCoinIndex=channelIndex;
			}
		}
		usedValue=value*ucCoinTypeValues[valueIndex];
		if (adBlueValue>usedValue)
		{
			adBlueValue=adBlueValue-usedValue;
		}
		else
		{
			adBlueValue=0;
		}
		valueIndex++;
	}
}

void ProcessCardTransaction()
{
	//1.24=>1.3
	uint16_t value=ui16BottonPrice/10;
	if (value*10<ui16BottonPrice)
	{
		value+=1;
	}	
	GenerateMultiPulseArray(value);

#ifdef DEBUG_MAIN
			printf("m-pulse start\r\n");
#endif
		RELAY_CONTROL_ON;
		ucRelayOutputStatus = TRUE;

		ucCoinOutChannel=1;						
		ui16PulseOutTimerIndex=0;

		ucMultiPulseDelay=MULTI_PULSE_INTERVAL_COUNT;
		ucCoinOutEnable=TRUE;
		ucPulseOutType=PULSE_OUT_CARD;
	
		ADBLUE_LED_ON;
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
		ResetAdBlueStatus();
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
	else if(SendCoinDataBufferPoint.QueueLen > 0)
	{
		ucCommand = TELEVEND_CMD_SEND_COIN_DATA;
	}
	else
	{
		ucCommand = TELEVEND_CMD_KEEP_ALIVE;		
	}
	return ucCommand;
}

uint8_t ProcessEventCode(uint16_t startIndex,uint16_t currentDataLength)
{
	uint8_t ucCommand=0;
#ifdef DEBUG_MAIN
	printf("EventCode:%02x  ",PaytefEventCode);
#endif
	if(PaytefEventCode == Event_Botton)
	{
		ucBottonID=PaytefInBuffer[startIndex+1];
		ucBottonPluse=PaytefInBuffer[startIndex+3];
		ui16BottonPrice=(uint16_t)(PaytefInBuffer[startIndex+4]<<8);
		ui16BottonPrice+=PaytefInBuffer[startIndex+5];
#ifdef DEBUG_MAIN
		printf("BottonID:%02x  BottonPrice:%04d  BottonPluse:%03d\r\n",ucBottonID,ui16BottonPrice,ucBottonPluse);
		printf("Card channel pulse on \r\n");
#endif	
		//处理脉冲
		runConfig.CardSum += ui16BottonPrice;
		flash_updata_write_frame();
		ProcessCardTransaction();			
		
		ui16StartToWaitPulse = 1;
		ucPulseOutType=PULSE_OUT_CARD;
		ucCommand=TELEVEND_CMD_END_SESSION;
		ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;	
	}
	else
	{
		ucCommand=TELEVEND_CMD_KEEP_ALIVE;
		ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;				
#ifdef DEBUG_PAYTEF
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
	
	if(PaytefInBufferPoint.QueueLen>=ucPaytefResponseBytesCount)
	{
#ifdef DEBUG_PAYTEF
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
#ifdef DEBUG_PAYTEF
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
			ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_PAYTEF
			printf("Find Reset ACK\r\n");
#endif			
		}
		else if (ucPaytefWaitLabel== TELEVEND_CMD_INFO)
		{
			ucCommand= TELEVEND_CMD_TIME;
			ucPaytefWaitLabel= TELEVEND_CMD_IDLE;
			ucPaytefCommandWaitIndex= TELEVEND_CMD_DELAY;
#ifdef DEBUG_PAYTEF
			printf("Find Info ACK\r\n");
#endif
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_TIME)
		{
			ucCommand = TELEVEND_CMD_ENABLE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;
			//设置时间:
			SetMciTime((uint8_t *)&PaytefInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_DATA_INDEX]);
#ifdef DEBUG_PAYTEF
			printf("Find Time Data\r\n");
#endif
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_ENABLE)
		{
			ucCommand = TELEVEND_CMD_KEEP_ALIVE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_PAYTEF
			printf("Find Enable ACK\r\n");
#endif
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_KEEP_ALIVE)
		{
			uint8_t CurrentCommunicationID=0;
			PaytefEventCode = PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX];
			CurrentCommunicationID=PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX+2];
			
			if (PaytefEventCode == Event_IDLE || (_Bool)ui16StartToWaitPulse)//无事件应答				//重复发送KEEP_ALIVE命令--或者等待脉冲
			{
				ucCommand=ProcessKeepAliveStatus();
				ucPaytefCommandWaitIndex = 0;				
				ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
#ifdef DEBUG_PAYTEF
				printf("Find Keep Alive ACK\r\n");
#endif
			}
			else if((uint8_t)(uiPaytefCommunicationID+1) == CurrentCommunicationID && !ui16StartToWaitPulse)
			{	
#ifdef DEBUG_PAYTEF
				printf("ui16PaytefCommunicationID:%02x\r\n",uiPaytefCommunicationID);
				printf("CurrentCommunicationID:%02x\r\n",CurrentCommunicationID);
#endif					
				ucCoinValidatorStatus=DISABLE_COIN_VALIDATOR;
				ucCommand = ProcessEventCode(ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX, currentDataLength);
				ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
				uiPaytefCommunicationID++;
			}
			else if(uiPaytefCommunicationID == CurrentCommunicationID)//该任务已经处理，直接发送ack  
			{
				ucCommand=TELEVEND_CMD_END_SESSION;
				ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_PAYTEF
				printf("Resend Event Return\r\n");
#endif
			}
			else//丢包过多
			{
				ucCommand=TELEVEND_CMD_KEEP_ALIVE;
				uiPaytefCommunicationID=PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX+2]-1;
				ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
				ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG_PAYTEF
				printf("loss a lot of Event\r\n");
#endif
			}
		}
		else if (ucPaytefWaitLabel == TELEVEND_CMD_END_SESSION)
		{
			ucCommand=TELEVEND_CMD_KEEP_ALIVE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;				
			
			if(PaytefEventCode == Event_Botton)
			{
				ucBottonID=0;
				ui16BottonPrice=0;
				PaytefEventCode = Event_IDLE;
			}
#ifdef DEBUG_PAYTEF
			printf("Find End Session ACK\r\n");
#endif
		}
		else if(ucPaytefWaitLabel == TELEVEND_CMD_SEND_COIN_DATA)
		{
			ucCommand=TELEVEND_CMD_KEEP_ALIVE;
			ucPaytefWaitLabel = TELEVEND_CMD_IDLE;
			ucPaytefCommandWaitIndex = TELEVEND_CMD_DELAY;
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
			AddDataToQueue(ucCommand,(typQueuePoint *)&PaytefCommandBufferPoint,(uint8_t *)&PaytefCommandBuffer);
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
#ifdef DEBUG_PAYTEF
			printf("No response for process: 0x%02x\r\n",ucPaytefWaitLabel);
			printf("OverTime,go to reset! \r\n");
#endif	
			//超时重新开始
//			ResetAdBlueStatus();
			ResetNayaxUnit();
		}
	}	
}

