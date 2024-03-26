#include "paytef.h"

const uint8_t ucVersionString[]={0x30,Version_1,0x2e,Version_2_High,Version_2_Low,0x2e,Version_3_High,Version_3_Low};

uint16_t GenerateMCICommand(uint8_t commandCode)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	PaytefOutBuffer[TELEVEND_COMMAND_INDEX]= commandCode;
	return sizeof(ucDefaultCommandBytes);
}
uint16_t GenerateMCIInfoCommand()
{
	uint8_t i;
	MemoryCopy((uint8_t *)&PaytefOutBuffer[0],(uint8_t *)&ucDefaultMCIInfoBytes[0],sizeof(ucDefaultMCIInfoBytes));
	i = TELEVEND_DATA_INDEX;
	//Version
	MemorySet((uint8_t*)&PaytefOutBuffer[TELEVEND_DATA_INDEX], 0x20, 0);
	MemoryCopy((uint8_t*)&PaytefOutBuffer[TELEVEND_DATA_INDEX], (uint8_t*)&ucVersionString, sizeof(ucVersionString));
	i += sizeof(ucVersionString);
	PaytefOutBuffer[i++] = (ucBootAppVersion[0] >> 4) + 0x30;
	PaytefOutBuffer[i++] = (ucBootAppVersion[0] & 0x0F) + 0x30;
	PaytefOutBuffer[i++] = (0x2e);
	PaytefOutBuffer[i++] = (ucBootAppVersion[1] >> 4) + 0x30;
	PaytefOutBuffer[i++] = (ucBootAppVersion[1] & 0x0F) + 0x30;
	PaytefOutBuffer[i++] = (0x2e);
	PaytefOutBuffer[i++] = (ucBootAppVersion[2] >> 4) + 0x30;
	PaytefOutBuffer[i++] = (ucBootAppVersion[2] & 0x0F) + 0x30;
	//SerialNumber
	MemorySet((uint8_t *)&PaytefOutBuffer[i],0x20,0);
	MemoryCopy((uint8_t *)&PaytefOutBuffer[i],(uint8_t *)&nayaxConfig.ucSerialNumber,sizeof(nayaxConfig.ucSerialNumber));
	return sizeof(ucDefaultMCIInfoBytes);
}
uint16_t GeneratefloatParameterItem(uint8_t* buffer, uint16_t index, float value)
{
	uint8_t tempString[4];
	uint16_t length;
	MemorySet((uint8_t*)&tempString, 0, 4);
	sprintf((char*)&tempString[0], "%04.2f", value);
	length = StringCopy(buffer, (uint8_t*)&tempString, sizeof(tempString));
	buffer[length] = ';';
  index += length+1;
	return index;
}
uint16_t GenerateSingleParameterItem(uint8_t *buffer,uint16_t index,uint16_t value)
{
	uint8_t tempString[4];
	uint16_t length;
	MemorySet((uint8_t*)&tempString, 0, 4);
	sprintf((char*)&tempString[0], "%d", value);
	length = StringCopy(buffer, (uint8_t*)&tempString, sizeof(tempString));
	buffer[length] = ';';
        index += length+1;
	return index;
}
uint16_t GenerateUploadParameterCommand()
{	
	uint16_t length = 1; 
	uint16_t index = TELEVEND_DATA_INDEX;
	uint16_t j = 0;
	//"3;Select Product;Premium;2.50;15;1;Comfort;2.00;7;1;Basic;1.20;3;1;#;1234567890abcdef;24;200;100;100;50;21;0;0;188.39.71.141;9095;2.0.0;0.0.0;100;800;"
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultCommandBytes[0], sizeof(ucDefaultCommandBytes));
	PaytefOutBuffer[TELEVEND_COMMAND_INDEX] = TELEVEND_CODE_UPLOAD_MCI_PARA;

	//?14??????
	//Button Count
	PaytefOutBuffer[index++] = nayaxConfig.ucLayoutID+0x30;
	PaytefOutBuffer[index++] = ';';
	//Title
	length = StringCopy((uint8_t*)&PaytefOutBuffer[index], (uint8_t*)&nayaxConfig.ucLayoutTitle[1], nayaxConfig.ucLayoutTitle[0]);
	index += length;
	PaytefOutBuffer[index++] = ';';
        
	for (j = 0; j < nayaxConfig.ucLayoutID; j++)
	{
		uint8_t i = j;
		uint16_t priceValue;
		float value;
		//Text
		length = StringCopy((uint8_t*)&PaytefOutBuffer[index], (uint8_t*)&nayaxConfig.ucLayoutZoneText[i][0][1], nayaxConfig.ucLayoutZoneText[i][0][0]);
		index += length;
		PaytefOutBuffer[index++] = ';';
		//Price
		priceValue = ((uint16_t)nayaxConfig.ucLayoutZoneText[i][1][0]) << 8;
		priceValue += nayaxConfig.ucLayoutZoneText[i][1][1];
		value = priceValue / 100.0f;
		index = GeneratefloatParameterItem((uint8_t*)&PaytefOutBuffer[index], index, value);
		//Time
		index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, nayaxConfig.ucLayoutZoneText[i][2][0]);
		//Enable
		PaytefOutBuffer[index++] = '1';
		PaytefOutBuffer[index++] = ';';
	}

	PaytefOutBuffer[index++] = '#';
	PaytefOutBuffer[index++] = ';';
	length=StringCopy((uint8_t*)&PaytefOutBuffer[index], (uint8_t*)&nayaxConfig.ucSerialNumber, sizeof(nayaxConfig.ucSerialNumber));
	index += length;
	PaytefOutBuffer[index++] = ';';
	index=GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, runConfig.ui16OnePulsePrice);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, runConfig.ui16NormalTouchlessCardValue);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, runConfig.ui16AdBlueFlowDelayCount/10);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, runConfig.ui16ContinuousOutPutDelayCount / 10);	
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, runConfig.ui16CurrentAdBluePulseFactor);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, nayaxConfig.ucConnectDateTime[0]);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, nayaxConfig.ucConnectDateTime[1]);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, nayaxConfig.ucConnectDateTime[2]);
	length = StringCopy((uint8_t*)&PaytefOutBuffer[index], (uint8_t*)&nayaxConfig.ucServerIP, sizeof(nayaxConfig.ucServerIP));
	index += length;
	PaytefOutBuffer[index++] = ';';
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, nayaxConfig.ui16ServerPort);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, nayaxConfig.ui16MinPrice);
	index = GenerateSingleParameterItem((uint8_t*)&PaytefOutBuffer[index], index, nayaxConfig.ui16MaxPrice);
	PaytefOutBuffer[index++] = '1';
	PaytefOutBuffer[index++] = ';';
	PaytefOutBuffer[index++] = '#';
	PaytefOutBuffer[index++] = ';';

	MemoryCopy((uint8_t*)&PaytefOutBuffer[index], (uint8_t*)&ucVersionString, sizeof(ucVersionString));
	index += sizeof(ucVersionString);
	PaytefOutBuffer[index++] = ';';
	PaytefOutBuffer[index++] = (ucBootAppVersion[0] >> 4) + 0x30;
	PaytefOutBuffer[index++] = (ucBootAppVersion[0] & 0x0F) + 0x30;
	PaytefOutBuffer[index++] = (0x2e);
	PaytefOutBuffer[index++] = (ucBootAppVersion[1] >> 4) + 0x30;
	PaytefOutBuffer[index++] = (ucBootAppVersion[1] & 0x0F) + 0x30;
	PaytefOutBuffer[index++] = (0x2e);
	PaytefOutBuffer[index++] = (ucBootAppVersion[2] >> 4) + 0x30;
	PaytefOutBuffer[index++] = (ucBootAppVersion[2] & 0x0F) + 0x30;
	PaytefOutBuffer[index++] = ';';
	//index += 2-3;
	PaytefOutBuffer[3] = index-2;
	return  index+2;
}


uint16_t GenerateBeginSessionCommand(uint8_t type,uint32_t creditValue)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultBeginSessionCommandBytes[0], sizeof(ucDefaultBeginSessionCommandBytes));
	PaytefOutBuffer[TELEVEND_DATA_INDEX] = type;
	PaytefOutBuffer[TELEVEND_DATA_INDEX+1] = (uint8_t)(creditValue >>24);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 2] = (uint8_t)(creditValue >> 16);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 3] = (uint8_t)(creditValue >> 8);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 4] = (uint8_t)(creditValue);
	return sizeof(ucDefaultBeginSessionCommandBytes);
}
uint16_t GenerateQueryFirmwareCommand(uint16_t id)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultQueryFirmwareCommandBytes[0], sizeof(ucDefaultQueryFirmwareCommandBytes));
	PaytefOutBuffer[TELEVEND_DATA_INDEX] = (uint8_t)(id<<8);
	PaytefOutBuffer[TELEVEND_DATA_INDEX+1] = (uint8_t)(id);
	return sizeof(ucDefaultQueryFirmwareCommandBytes);
}
uint16_t GenerateStartTransactionCommand(uint8_t type, uint32_t creditValue)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultStartTransactionCommandBytes[0], sizeof(ucDefaultStartTransactionCommandBytes));
	PaytefOutBuffer[TELEVEND_DATA_INDEX] = type;
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 1] = (uint8_t)(creditValue >> 24);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 2] = (uint8_t)(creditValue >> 16);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 3] = (uint8_t)(creditValue >> 8);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 4] = (uint8_t)(creditValue);
	return sizeof(ucDefaultStartTransactionCommandBytes);
}
uint16_t GenerateSendCoinSummaryCommand(uint32_t creditValue)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultCoinSummaryCommandBytes[0], sizeof(ucDefaultCoinSummaryCommandBytes));
	PaytefOutBuffer[TELEVEND_DATA_INDEX] = (uint8_t)(creditValue >> 24);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 1] = (uint8_t)(creditValue >> 16);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 2] = (uint8_t)(creditValue >> 8);
	PaytefOutBuffer[TELEVEND_DATA_INDEX + 3] = (uint8_t)(creditValue);

	return sizeof(ucDefaultCoinSummaryCommandBytes);
}
uint16_t GenerateEndSessionCommand(uint8_t status)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultEndSessionCommandBytes[0], sizeof(ucDefaultEndSessionCommandBytes));
	PaytefOutBuffer[TELEVEND_DATA_INDEX] = status;
	return sizeof(ucDefaultEndSessionCommandBytes);
}
uint16_t GenerateKeepAliveCommand(uint8_t type)
{
	MemoryCopy((uint8_t*)&PaytefOutBuffer[0], (uint8_t*)&ucDefaultKeepAliveCommandBytes[0], sizeof(ucDefaultKeepAliveCommandBytes));
	PaytefOutBuffer[TELEVEND_DATA_INDEX] = type;
	return sizeof(ucDefaultKeepAliveCommandBytes);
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
			uint8_t command = PaytefCommandBuffer[i];
			uint16_t bufferLength = 0;
			if (command == TELEVEND_CMD_RESET)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CODE_RESET);
				ucNayaxResponseBytesCount = sizeof(ucDefaultACKBytes);
				ucResponseFunctionCode = TELEVEND_CODE_RESET;
#ifdef DEBUG
		printf("Send Reset command, wait ACK\r\n");
#endif
			}
			else if(command== TELEVEND_CMD_INFO)
			{
				bufferLength=GenerateMCIInfoCommand();
				ucNayaxResponseBytesCount= sizeof(ucDefaultACKBytes);
				ucResponseFunctionCode = TELEVEND_CODE_INFO;
#ifdef DEBUG
				printf("Send MCI info, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_TIME)
			{
				bufferLength = GenerateMCICommand(command);
				ucNayaxResponseBytesCount =6+9;
				ucResponseFunctionCode = TELEVEND_CODE_TIME;
#ifdef DEBUG
		printf("Send Time Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_UPLOAD_MCI_PARA)
			{
				bufferLength = GenerateUploadParameterCommand();
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_UPLOAD_MCI_PARA;
#ifdef DEBUG
		printf("Send Upload MCI Parameters Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_QUERY_MCI_PARA)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CODE_QUERY_MCI_PARA);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_QUERY_MCI_PARA;
#ifdef DEBUG
		printf("Send Query MCI Parameters Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_QUERY_PLC_PARA)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CODE_QUERY_PLC_PARA);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_QUERY_PLC_PARA;
#ifdef DEBUG
		printf("Send Query PLC Parameters Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_ENABLE)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CODE_ENABLE);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_ENABLE;
#ifdef DEBUG
		printf("Send Enable Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_KEEP_ALIVE)
			{
				bufferLength = GenerateKeepAliveCommand((ui16StartToWaitPulse>0?1:0));
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_KEEP_ALIVE;
#ifdef DEBUG
		printf("Keep Alive, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_NORMAL_SESSION)
			{
				bufferLength = GenerateBeginSessionCommand(0,0);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_BEGIN_SESSION;
#ifdef DEBUG
		printf("Begin Normal Session, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_AUTH_SESSION)
			{
				bufferLength = GenerateBeginSessionCommand(1, ui16TouchlessCardValue);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_BEGIN_SESSION;
#ifdef DEBUG
		printf("Begin Pre-Authorization Session, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_QUERY_FIRMWARE)
			{
				bufferLength = GenerateQueryFirmwareCommand(ui16CurrentUpdatePackageID);
				ucNayaxResponseBytesCount = 10;
				ucResponseFunctionCode = TELEVEND_CODE_QUERY_FIRMWARE;
#ifdef DEBUG
		printf("Send Query Firmware Command, wait ACK\r\n");
#endif
				}
			else if (command == TELEVEND_CMD_QUERY_CARD)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CODE_QUERY_CARD);
				ucNayaxResponseBytesCount = 10;
				ucResponseFunctionCode = TELEVEND_CODE_QUERY_CARD;
#ifdef DEBUG
		printf("Send Query Card Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_START_TRANS)
			{
				bufferLength = GenerateStartTransactionCommand(0, ui16TouchlessCardValue);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_START_TRANS;
				ucTransactionType = TELEVEND_TRANS_CARD;
#ifdef DEBUG
		printf("Start Card Transaction Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_COIN_TRANS)
			{
				bufferLength = GenerateStartTransactionCommand(1, ui16CashValue);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_START_TRANS;
				ucTransactionType = TELEVEND_TRANS_COIN;
#ifdef DEBUG
		printf("Start Coin Transaction Command, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_SUMMARY)
			{
				bufferLength = GenerateSendCoinSummaryCommand(ui16CashValue);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_SUMMARY;
				ucTransactionType = TELEVEND_TRANS_SUM;
#ifdef DEBUG
		printf("Send Coin Summary Command, wait ACK\r\n");
#endif
				}
			else if (command == TELEVEND_CMD_QUERY_TRANS)
			{
				bufferLength = GenerateMCICommand(TELEVEND_CODE_QUERY_TRANS);
				ucNayaxResponseBytesCount = 10;
				ucResponseFunctionCode = TELEVEND_CODE_QUERY_TRANS;
#ifdef DEBUG
		printf("Query Transaction Result, wait ACK\r\n");
#endif
			}
			else if (command == TELEVEND_CMD_END_SESSION)
			{
				bufferLength = GenerateEndSessionCommand(ucSessionStatus-1);
				ucNayaxResponseBytesCount = 9;
				ucResponseFunctionCode = TELEVEND_CODE_END_SESSION;
#ifdef DEBUG
		printf("End Session Command, wait ACK\r\n");
#endif
			}
			if(bufferLength>0)
			{
				ucNayaxWaitLabel = command;
				ui16TCROverTimeCount = ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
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

			ui16CRCValue = ((uint16_t)dataBuffer[crcValueIndex]) << 8;
			ui16CRCValue += dataBuffer[crcValueIndex+1];
			if(TRUE || ui16CRCValue== GenerateCRC16Value((uint8_t *)&dataBuffer[startIndex],currentDataLength))
			{
				*ui16CurrentBufferHeadIndex=startIndex;
				//协议长度等于上述长度加上校验字节长度
        finalDataLength=currentDataLength+2;
	
				if(dataBuffer[startIndex+ TELEVEND_COMMAND_INDEX]==ucResponseFunctionCode)
				{
					return finalDataLength;
				}
				else
				{
					return 0;
				}
				                                
			}
			else
			{
				return 0;
			}
			//不会走到这里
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

void ResetCoinBuffer(uint8_t isOnline)
{
	uint8_t header=ucCoinInBufferPoint.Head;
	uint8_t tail=ucCoinInBufferPoint.Tail;
	uint8_t isSave=FALSE;
	if (header<tail)
	{
		isSave=TRUE;
	}
	else
	{
		return;
	}
	while(header<tail)
	{
		if (header<tail)
		{
			uint16_t coinSumValue=ucCoinInBuffer[header];
			nayaxConfig.ui16CoinSum+=coinSumValue/10;
		}
		header++;
	}
	ClearQueue((typQueuePoint *)&ucCoinInBuffer);
	if (isSave)
	{
#ifdef DEBUG
		printf("CoinSum:%06.1f\r\n",nayaxConfig.ui16CoinSum/10.0f);	
#endif	
//		if (isOnline)
//		{
//			GetTelevendTime((uint8_t*)&nayaxConfig.ucOnlineTime[0]);
//		}
//		else
//		{
//			GetTelevendTime((uint8_t*)&nayaxConfig.ucOfflineTime[0]);
//		}
//		ucSaveCardAccountDelayIndex=SAVE_FLASH_DELAY_SECOND;
	}
}
void ResetNayaxUnit()
{
	ucNayaxCommandWaitIndex=TELEVEND_CMD_DELAY;
	ucNayaxResponseBytesCount=sizeof(ucDefaultACKBytes);
	ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
	if(ucNayaxWaitLabel!= TELEVEND_CMD_RESET)
	{
#ifdef DEBUG
		printf("Start to send Reset Command\r\n");
#endif
	}	
	ucNayaxWaitLabel= TELEVEND_CMD_RESET;	
	
	ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[TELEVEND_CMD_RESET];
	ui16TCROverTimeIndex=0;
	ucNayaxAfterCoinDelay=0;
	
	MemorySet((uint8_t *)&PaytefCommandBuffer,0,sizeof(PaytefCommandBuffer));
	
	ui16CurrentUpdatePackageID=0;
	ui32PreauthorizePulseCount=0;
	ucResponseFunctionCode=0;
	ui16StartToWaitPulse = 0;
}

void ResetAdBlueStatus()
{
//	//V3.4.5 ResetAdBlueStatus???????????
//	//20170513: ??ResetAdBlueStatus?,???????,?????
//	//20180123:???????????????
//	if (ucCheckMagCardStatus>=WAIT_LOC_CARD_CHECK && ucCheckMagCardStatus<=CHECK_RMT_CARD_PASS)
//	{
//		return;
//	}

//	if (ucCheckMagCardStatus==MAG_CARD_ADBLUE_DELAY && (ucPulseOutType==PULSE_OUT_MAG_CARD || ucPulseOutType==PULSE_OUT_MAG_CARD_ADBLUE) && ui16MagCardAdBlueDelayCount>0)
//	{
//		return;
//	}
//	//?????
//	touchlessCardInBufferPoint.Len=TOUCHLESS_CARD_IN_BUFFER_LENGTH;

//	ucCheckMagCardStatus=NOT_PROCESS_MAG_CARD;
//	ucCheckMagCardError=NO_CARD_FAIL;

//	ui16MagCardAdBlueDelayCount=0;
//	ucMultiPulseAdBlueLEDDelay=0;

//	ucPulseOutType=PULSE_OUT_NA;
//	COIN_CHANNEL  &=~ucCoinTypePins[0];
//	RELAY_CONTROL_OFF;
//	ucRelayOutputStatus=FALSE;

//	ui16CurrentAdBlueLtrPulses=0;
//	
//	ucCoinOutChannel=0;
//	ucCoinOutEnable=FALSE;
//	//20170511:?????????
//	ui16PulseOutTimerIndex=0xFF;
//  FLOW_LED_OFF;
//        
//	 //20170527: ??Adblue????/????

//	ucNewAdBlueButtonIndex=0;

//	ucAdBlueLEDOn=FALSE;
//	ucAdBlueLEDToggle=TRUE;
//	ucTouchlessCardLEDOn=FALSE;
//	ucTouchlessCardLEDToggle=FALSE;

//	outputPulse=FALSE;
//	//20190217:????????
//	//20200102: ?????? 
//	//????,????????
//	//20200208: ?????????????,????????
//	ui16TouchlessCardValue=runConfig.ui16NormalTouchlessCardValue;
//	//ui16TouchlessCardValue=adBlueConfig.ui16AdBlueLtrCoinValue[0];

//	ui16CashValue=0;
//	ui16StartToWaitPulse = 0;
//	ucSessionStatus = 0;
//	//ucCardStatus = 0;

//	ucCoinOutputStatus = FALSE;
//	ucTransactionType = 0;
}


uint8_t ProcessMCIParametersFromTelevend(uint8_t *dataBuffer)
{
	
}
void SaveConfigInFlash()
{
	
}
void SetTelevendTime(uint8_t* televendTime)
{
	
}
uint8_t ProcessKeepAliveStatus()
{
	uint8_t ucCommand;
	ucCommand = TELEVEND_CMD_KEEP_ALIVE;
	return ucCommand;
}
uint8_t ProcessEventCode(uint16_t startIndex,uint16_t currentDataLength)
{
	
}
uint8_t ProcessCardPresentACKCode(uint8_t cardCode)
{
	
}
uint8_t ProcessTransactionACKCode(uint8_t transactionCode)
{
	
}



void ProccessPaytefUARTInBuffer()
{
	uint8_t i=0;
	uint16_t Length=0;
	uint8_t ucCommand= TELEVEND_CMD_IDLE;
	uint8_t ucFunctionCode,ucACKCode;

	enum TRUE_OR_FALSE proccessStatus=FALSE;
	uint16_t ui16CurrentBufferHeadIndex=0;
	uint8_t ucString[16];
	uint16_t currentDataLength;
	
	if(PaytefInBufferPoint.QueueLen>=ucNayaxResponseBytesCount)
	{
		//长度为20有待商榷
		Length=(PaytefInBufferPoint.QueueLen>20)?20:PaytefInBufferPoint.QueueLen;
#ifdef DEBUG
		printf("RX:%d\r\n",PaytefInBufferPoint.QueueLen);
		for(i=0;i<Length;i++)
		{
			uint8_t dataValue=PaytefInBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif		
		if(ucNayaxWaitLabel== TELEVEND_CMD_RESET && PaytefInBufferPoint.QueueLen!=ucNayaxResponseBytesCount)
		{
			ClearQueue((typQueuePoint *)&PaytefInBufferPoint);
			return;
		}
		currentDataLength=FindNayaxInBufferDataHead((uint8_t *)&PaytefInBuffer,0,PaytefInBufferPoint.QueueLen,(uint16_t *)&ui16CurrentBufferHeadIndex);
		if(currentDataLength>0)
		{
			ucFunctionCode=PaytefInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_COMMAND_INDEX];
			ucACKCode = PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_COMMAND_INDEX+1];
#ifdef DEBUG
		printf("Reply Command Code:%d\r\n",ucFunctionCode);
		printf("Reply ACK Code:%d\r\n",ucACKCode);
#endif	
			proccessStatus= (ucACKCode==0);
		}
	}	
	if(proccessStatus==TRUE)
	{
		if (ucNayaxWaitLabel== TELEVEND_CMD_RESET)
		{
			ResetCoinBuffer(TRUE);
//			if (ucFunctionCode== TELEVEND_CODE_RESET)
			{
				ucCommand= TELEVEND_CMD_INFO;
				ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
				//立即发送
				ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
#ifdef DEBUG
			printf("Find Reset ACK\r\n");
#endif
			}			
		}
		else if (ucNayaxWaitLabel== TELEVEND_CMD_INFO)
		{
			//if (ucFunctionCode== TELEVEND_CODE_INFO)
			{
				ucNayaxCommandWaitIndex= TELEVEND_CMD_DELAY;
				ucCommand= TELEVEND_CMD_TIME;
				ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
#ifdef DEBUG
			printf("Find Info ACK\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel== TELEVEND_CMD_TIME)
		{
			//if(ucFunctionCode== TELEVEND_CODE_TIME)
			{
				ucNayaxCommandWaitIndex= TELEVEND_CMD_DELAY;
				ucCommand= TELEVEND_CMD_UPLOAD_MCI_PARA;
				ucNayaxWaitLabel= TELEVEND_CMD_IDLE;
				//设置时间:
				SetTelevendTime((uint8_t *)&PaytefInBuffer[ui16CurrentBufferHeadIndex+ TELEVEND_DATA_INDEX +1]);
#ifdef DEBUG
			printf("Find Time Data\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_UPLOAD_MCI_PARA)
		{
			//if(ucFunctionCode== TELEVEND_CODE_UPLOAD_MCI_PARA)
			{
			ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
      ucCommand = TELEVEND_CMD_ENABLE;
			ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
#ifdef DEBUG
			printf("Find Uplaod MCI Parameter Response\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_QUERY_MCI_PARA)
		{
			//if (ucFunctionCode == TELEVEND_CODE_QUERY_MCI_PARA)
			{
				ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
				ucCommand = TELEVEND_CMD_KEEP_ALIVE;
				ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
#ifdef DEBUG
				printf("Find MCI Parameters: ");
#endif
				if (currentDataLength+2 > TELEVEND_MIN_ACK_LENGTH)
				{
					uint8_t layoutResult;
					//设置参数，待修改
					layoutResult = ProcessMCIParametersFromTelevend((uint8_t*)&PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX + 1]);
					//出错时不保存数据
					if (layoutResult)
					{
						SaveConfigInFlash();
#ifdef DEBUG
						printf("Saved!\r\n");
#endif
					}
					else
					{
#ifdef DEBUG
						printf("Error!\r\n");
#endif
					}
				}
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_ENABLE)
		{
			//if (ucFunctionCode == TELEVEND_CODE_ENABLE)
			{
				ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
				ucCommand = TELEVEND_CMD_KEEP_ALIVE;
				ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
#ifdef DEBUG
				printf("Find Enable ACK\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_KEEP_ALIVE)
		{
#ifdef DEBUG
			printf("Find Keep Alive ACK\r\n");
#endif
			//无事件应答
			if (currentDataLength == TELEVEND_MIN_ACK_LENGTH)
			{
				ucCommand=ProcessKeepAliveStatus();
				//重复发送KEEP_ALIVE命令--等待命令
				ucNayaxCommandWaitIndex = 0;				
				ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
			}
			else
			{
//				ucTouchlessCardLEDToggle = TRUE;
//				ucTouchlessCardLEDOn = FALSE;
				ucCommand = ProcessEventCode(ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX + 1, currentDataLength);
				ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
			}
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_NORMAL_SESSION)
		{
#ifdef DEBUG
			printf("Find Normal Session ACK\r\n");
#endif
			ucNayaxCommandWaitIndex = 0;
			ucCommand = TELEVEND_CMD_QUERY_CARD;
			ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_AUTH_SESSION)
		{
#ifdef DEBUG
			printf("Find Preauthorize Session ACK!\r\n");
#endif
			ucNayaxCommandWaitIndex = 0;
			ucCommand = TELEVEND_CMD_QUERY_CARD;
			ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_QUERY_CARD)
		{
#ifdef DEBUG
			printf("Find Query Card ACK!\r\n");
#endif
			ucCommand=ProcessCardPresentACKCode(PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX + 1]);
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_START_TRANS)
		{
#ifdef DEBUG
			printf("Find Start Transaction ACK!\r\n");
#endif
			ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
			ucCommand = TELEVEND_CMD_QUERY_TRANS;
			ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_SUMMARY)
		{
#ifdef DEBUG
			printf("Find Coin Summary ACK!\r\n");
#endif
			ucNayaxCommandWaitIndex = TELEVEND_CMD_DELAY;
			ucCommand = TELEVEND_CMD_QUERY_TRANS;
			ucNayaxWaitLabel = TELEVEND_CMD_IDLE;			
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_QUERY_TRANS)
		{
#ifdef DEBUG
			printf("Find Query Transaction ACK!\r\n");
#endif
			ucCommand=ProcessTransactionACKCode(PaytefInBuffer[ui16CurrentBufferHeadIndex + TELEVEND_DATA_INDEX + 1]);
			ucNayaxAfterCoinDelay = NAYAX_COIN_INTERNAL;			
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_END_SESSION)
		{
#ifdef DEBUG
			printf("Find End Session ACK!\r\n");
#endif
//			if (ucPreauthorizeStatus)
			{
				//预授权模式下，不关闭刷卡机，不再进入等待脉冲模式，此步交易结束
#ifdef DEBUG
				printf("Preauthorisation Finish, Reset Status\r\n");
#endif
				//结束交易 指示灯--亮
//				ucTouchlessCardLEDOn = FALSE;
//				ucTouchlessCardLEDToggle = TRUE;
				ResetAdBlueStatus();
				ucCommand = TELEVEND_CMD_KEEP_ALIVE;
				ucCoinValidatorStatus =INITIALIZE_COIN_VALIDATOR;
			}
//			else
			{
				if (ucSessionStatus == TELEVEND_VEND_APPV)
				{
					ucSessionStatus = TELEVEND_NO_VEND_RESULT;
					ui16StartToWaitPulse = 1;
					ucNayaxCommandWaitIndex = 0;
					ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
#ifdef DEBUG
				printf("Start to wait flow pulse in Normal Mode\r\n");
#endif
					ucCommand = TELEVEND_CMD_KEEP_ALIVE;
				}
				else
				{
					ui16StartToWaitPulse = 0;
					ucSessionStatus = 0;
					ucCommand = TELEVEND_CMD_KEEP_ALIVE;
					ucCoinValidatorStatus =INITIALIZE_COIN_VALIDATOR;
				}
			}
			//执行用户使用设备的功能
			ucNayaxCommandWaitIndex = 0;
			ucNayaxWaitLabel = TELEVEND_CMD_IDLE;
		}	
		else if (ucNayaxWaitLabel == TELEVEND_CMD_DISABLE)
		{
#ifdef DEBUG
			printf("Find Disable ACK!\r\n");
#endif			
		}
		else if (ucNayaxWaitLabel == TELEVEND_CMD_QUERY_FIRMWARE)
		{
			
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
			//ucCurrentAdBlueLtrIndex = 0;
			ClearQueue((typQueuePoint*)&PaytefCommandBufferPoint);
			ClearQueue((typQueuePoint*)&PaytefInBufferPoint);
#ifdef DEBUG
		printf("No response for process: 0x%02x\r\n",ucNayaxWaitLabel);
		printf("OverTime,go to reset! \r\n");
#endif				
			
			//超时重新开始
			ResetAdBlueStatus();
			ResetNayaxUnit();
			//读卡器复位前，要保存当前投币队列
			ResetCoinBuffer(FALSE);
		}
	}
	
}











