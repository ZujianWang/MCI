#include "parameterSetting.h"

uint8_t UpdateAccountConfig(uint8_t *inBuffer,uint8_t *outBuffer,uint16_t currentPackageLength)
{
//	uchar i=0;
//	//??
//	outBuffer[0]=1;
//	
//	uchar setting=inBuffer[i++];
//	i+=sizeof(ucPCBTime);

//	cardConfig.cardConfigPoint.ui16Head=0;
//	cardConfig.cardConfigPoint.ui16Tail=0;
//	cardConfig.cardConfigPoint.ui16QueueLen=0;

//	while(i<currentPackageLength)
//	{
//		//ID(1~16)
//		uchar cardID=inBuffer[i++];

//		if (cardID>ACCOUNT_CONFIG_COUNT || cardID==0)
//		{
//			outBuffer[0]=0;
//			i+=sizeof(cardConfig.accountConfig[0].ucAccount)+1;
//		}
//		else
//		{
//			uchar index=cardID-1;

//			cardConfig.cardConfigPoint.ui16Tail++;
//			cardConfig.cardConfigPoint.ui16QueueLen++;

//			cardConfig.accountConfig[index].ucID= cardID;
//			//??
//			MemoryCopy((uchar *)&cardConfig.accountConfig[index].ucAccount,(uchar *)&inBuffer[i],sizeof(cardConfig.accountConfig[index].ucAccount));
//			i+=sizeof(cardConfig.accountConfig[index].ucAccount);
//			MemorySet((uchar *)&cardConfig.accountConfig[index].ucReserve,0,sizeof(cardConfig.accountConfig[index].ucReserve));
//		}
//	}

//	if (setting && 0x01==0x01)
//	{
//		UpdatePcbRTC((uchar *)&inBuffer[1]);
//		//ui16CardAccountCheckSum=CalculateAccountCheckSum((typQueuePoint *)&flashCardConfigPoint,(typAccountConfig *)&accountConfig);
//		ucSaveCardAccountDelayIndex=1;

//		//AddDataToQueue(SAVE_ACCOUNT_CONFIG, (typQueuePoint *)&highEventQueuePoint,(uchar *)&highEventQueue);
//	}
//	return 1;
}

uint8_t UpdateAdBlueConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
//	uint8_t i=0,j;
//	uint8_t count=inBuffer[i++];
//	for (j=0;j<count;j++)
//	{
//		//??
//		uint16_t ltr=((uint16_t)inBuffer[i++])<<8;
//		ltr+=inBuffer[i++];
//		//??
//		uint16_t value=((uint16_t)inBuffer[i++])<<8;
//		value+=inBuffer[i++];
//		adBlueConfig.ui16AdBlueLtrNumberValue[j]=ltr;
//		adBlueConfig.ui16AdBlueLtrCoinValue[j]=value;
//	}
//	//20170712: ?????????,Adblue???????
//	for (j=0;j<count;j++)
//	{
//		//??
//		uint16_t pulse=((uint16_t)inBuffer[i++])<<8;
//		pulse+=inBuffer[i++];
//		adBlueConfig.ui16AdBluePulseValue[j]=pulse;
//	}
//	return 1;
}

uint8_t UpdateRunConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
//	uint8_t i=0;
//	runConfig.ui16NormalTouchlessCardValue=((uint16)inBuffer[i++])<<8;
//	runConfig.ui16NormalTouchlessCardValue+=inBuffer[i++];
//	runConfig.ui16AdBlueFlowDelayCount=((uint16)inBuffer[i++])<<8;
//	runConfig.ui16AdBlueFlowDelayCount+=inBuffer[i++];
//	runConfig.ui16ContinuousOutPutDelayCount=((uint16)inBuffer[i++])<<8;
//	runConfig.ui16ContinuousOutPutDelayCount+=inBuffer[i++];
//	runConfig.ui16CurrentAdBluePulseFactor=((uint16)inBuffer[i++])<<8;
//	runConfig.ui16CurrentAdBluePulseFactor+=inBuffer[i++];

//	//20190320:?????????
//	runConfig.ui16DefaultPulse=((uint16)inBuffer[i++])<<8;
//	runConfig.ui16DefaultPulse=inBuffer[i++];
//	runConfig.ui16OnePulsePrice=((uint16)inBuffer[i++])<<8;
//	runConfig.ui16OnePulsePrice=inBuffer[i++];
//	runConfig.ui16DefaultVolume=((uint16)inBuffer[i++])<<8;
//	runConfig.ui16DefaultVolume=inBuffer[i++];

//	//20200102: ?????? 
//	//??????????,???????,??????????
//	//ui16NormalTouchlessCardValue??????
//	//20200208: ?????????????,????????
//	ui16TouchlessCardValue=runConfig.ui16NormalTouchlessCardValue;
//	
//	return 1;
}

uint16_t GenerateAccountPackage(uint8_t flashZone,uint8_t *buffer)
{
//	uint16 i=0;
//	uchar j=0;
//	//uint16 ui16Temp;

//	uchar head=0;
//	//CheckCardConfigPoint();

//	uchar tail=cardConfig.cardConfigPoint.ui16Tail;
//	if (head<tail)
//	{
//		//??
//		buffer[i++]=1;
//	}
//	else
//	{
//		//??-???
//		buffer[i++]=0;
//		return i;
//	}
//	MemoryCopy((uchar *)&buffer[i],(uchar *)&ucSaveAccountTime,sizeof(ucSaveAccountTime));
//	i+=sizeof(ucSaveAccountTime);
//	for (j=head;j<tail;j++)
//	{
//		//ID
//		buffer[i++]=cardConfig.accountConfig[j].ucID;
//		//??
//		MemoryCopy((uchar *)&buffer[i],(uchar *)&cardConfig.accountConfig[j].ucAccount,sizeof(cardConfig.accountConfig[j].ucAccount));
//		i+=sizeof(cardConfig.accountConfig[j].ucAccount);
//		//???
//		//MemoryCopy((uchar *)&buffer[i],(uchar *)&accountConfig[j].ucValidDate,sizeof(accountConfig[j].ucValidDate));
//		//i+=sizeof(accountConfig[j].ucValidDate);
//	}
//	return i;
}

uint8_t GenerateAdBluePackage(uint8_t *buffer)
{
//	uint16 i=0;
//	uchar j=0;

//	//20210510: ????????6?
//	buffer[i++]=6;
//	for (j=0;j<6;j++)
//	{
//		//??
//		buffer[i++]=(uint8_t)(adBlueConfig.ui16AdBlueLtrNumberValue[j]>>8);
//		buffer[i++]=(uint8_t)(adBlueConfig.ui16AdBlueLtrNumberValue[j]);
//		//??
//		buffer[i++]=(uint8_t)(adBlueConfig.ui16AdBlueLtrCoinValue[j]>>8);
//		buffer[i++]=(uint8_t)(adBlueConfig.ui16AdBlueLtrCoinValue[j]);
//	}
//	//20170731: ?????????,Adblue???????
//	for (j=0;j<6;j++)
//	{
//		//??
//		buffer[i++]=(uchar)(adBlueConfig.ui16AdBluePulseValue[j]>>8);
//		buffer[i++]=(uchar)(adBlueConfig.ui16AdBluePulseValue[j]);
//	}
//	return i;
}

uint8_t GenerateRunSettingPackage(uint8_t *buffer)
{
//	uint16 i=0;

//	buffer[i++]=(uchar)(runConfig.ui16NormalTouchlessCardValue>>8);
//	buffer[i++]=(uchar)(runConfig.ui16NormalTouchlessCardValue);
//	buffer[i++]=(uchar)(runConfig.ui16AdBlueFlowDelayCount>>8);
//	buffer[i++]=(uchar)(runConfig.ui16AdBlueFlowDelayCount);
//	buffer[i++]=(uchar)(runConfig.ui16ContinuousOutPutDelayCount>>8);
//	buffer[i++]=(uchar)(runConfig.ui16ContinuousOutPutDelayCount);
//	buffer[i++]=(uchar)(runConfig.ui16CurrentAdBluePulseFactor>>8);
//	buffer[i++]=(uchar)(runConfig.ui16CurrentAdBluePulseFactor);
//	//20190320:?????????
//	buffer[i++]=(uchar)(runConfig.ui16DefaultPulse>>8);
//	buffer[i++]=(uchar)(runConfig.ui16DefaultPulse);
//	buffer[i++]=(uchar)(runConfig.ui16OnePulsePrice>>8);
//	buffer[i++]=(uchar)(runConfig.ui16OnePulsePrice);
//	buffer[i++]=(uchar)(runConfig.ui16DefaultVolume>>8);
//	buffer[i++]=(uchar)(runConfig.ui16DefaultVolume);
//	return i;
}

uint8_t GenerateTransactionDataPackage(uint8_t *buffer)
{
//	uint16 i=0;
//	//uchar j=0;
//	//uint16 ui16Temp;
//	//IMEI?
//	MemoryCopy((uchar *)&buffer[i],(uchar *)&ucMainBoardIMEI,sizeof(ucMainBoardIMEI));
//	i+=sizeof(ucMainBoardIMEI);
//	//???
//	buffer[i++]=ucMainboardVersionHigh;
//	buffer[i++]=ucMainboardVersionLow;
//	////??
//	buffer[i++]=ucCurrentGPRSSignalIntensity;
//	//????
//	MemoryCopy((uchar *)&buffer[i],(uchar *)&ucTransactionData,sizeof(ucTransactionData));
//	i+=sizeof(ucTransactionData);
//	return i;
}

uint8_t GenerateNayaxSettingPackage(uint8_t *buffer)
{
//	uint16 i=0;
//	MemoryCopy((uchar *)&buffer[i],(uchar *)&nayaxConfig.ucSerialNumber,sizeof(nayaxConfig.ucSerialNumber));
//	i+=sizeof(nayaxConfig.ucSerialNumber);

//	buffer[i++]=nayaxConfig.ucConnectDateTime[0];
//	buffer[i++]=nayaxConfig.ucConnectDateTime[1];
//	buffer[i++]=nayaxConfig.ucConnectDateTime[2];

//	MemoryCopy((uchar *)&buffer[i],(uchar *)&nayaxConfig.ucServerIP,sizeof(nayaxConfig.ucServerIP));
//	i+=sizeof(nayaxConfig.ucServerIP);
//	buffer[i++]=(uchar)(nayaxConfig.ui16ServerPort>>8);
//	buffer[i++]=(uchar)(nayaxConfig.ui16ServerPort);

//	//20190803:??Airserv????
//	MemoryCopy((uchar *)&buffer[i],(uchar *)&nayaxConfig.ucDomainAddtion,sizeof(nayaxConfig.ucDomainAddtion));
//	i+=sizeof(nayaxConfig.ucDomainAddtion);

//	//20191104:????????
//	buffer[i++]=(uchar)(nayaxConfig.ui16CoinSum>>8);
//	buffer[i++]=(uchar)(nayaxConfig.ui16CoinSum);

//	//20191212: ????????????10??
//	MemoryCopy((uchar *)&buffer[i],(uchar *)&nayaxConfig.ucWordPrice,sizeof(nayaxConfig.ucWordPrice));
//	i+=sizeof(nayaxConfig.ucWordPrice);

//	//??
//	buffer[i++]=(uchar)(nayaxConfig.ui16MinPrice>>8);
//	buffer[i++]=(uchar)(nayaxConfig.ui16MinPrice);
//	buffer[i++]=(uchar)(nayaxConfig.ui16MaxPrice>>8);
//	buffer[i++]=(uchar)(nayaxConfig.ui16MaxPrice);
//	//Layout //ID:1
//	buffer[i++]=nayaxConfig.ucLayoutID;
//	uchar currentLayoutIndex=nayaxConfig.ucLayoutID-1;
//	//Title
//	buffer[i++]=nayaxConfig.ucLayoutTitle[0];
//	MemoryCopy((uchar *)&buffer[i],(uchar *)&nayaxConfig.ucLayoutTitle[1],nayaxConfig.ucLayoutTitle[0]);
//	i+=nayaxConfig.ucLayoutTitle[0];
//	//Texts
//	uchar row=ucLayoutDesign[currentLayoutIndex][0];
//	uchar col=ucLayoutDesign[currentLayoutIndex][1];
//	for (uchar k = 0; k < row; k++)
//	{
//		for (uchar j = 0; j < col; j++)
//		{
//			buffer[i++]=nayaxConfig.ucLayoutZoneText[k][j][0];
//			MemoryCopy((uchar *)&buffer[i],(uchar *)&nayaxConfig.ucLayoutZoneText[k][j][1],nayaxConfig.ucLayoutZoneText[k][j][0]);
//			i+=nayaxConfig.ucLayoutZoneText[k][j][0];
//		}
//	}
//	//Price
//	for (uchar k = 0; k < row; k++)
//	{
//		buffer[i++]=(uchar)(nayaxConfig.ui16Price[k]>>8);
//		buffer[i++]=(uchar)(nayaxConfig.ui16Price[k]);
//	}
//	//Buttons
//	buffer[i++]=nayaxConfig.ucButtonCount;
//	for (uchar k = 0; k < nayaxConfig.ucButtonCount; k++)
//	{
//		buffer[i++]=nayaxConfig.ucButtonID[k];
//	}
//	//20210930: ?????????
//	//????
//	buffer[i++]=nayaxConfig.ucTempValue;
//	return i;
}

uint8_t UpdateNayaxConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
//	uint16 i=0;
//	
//	MemoryCopy((uchar *)&nayaxConfig.ucSerialNumber[0],(uchar *)&inBuffer[i],sizeof(nayaxConfig.ucSerialNumber));
//	i+=sizeof(nayaxConfig.ucSerialNumber);

//	MemoryCopy((uchar *)&nayaxConfig.ucConnectDateTime[0],(uchar *)&inBuffer[i],sizeof(nayaxConfig.ucConnectDateTime));
//	i+=sizeof(nayaxConfig.ucConnectDateTime);
//	MemoryCopy((uchar *)&nayaxConfig.ucServerIP[0],(uchar *)&inBuffer[i],sizeof(nayaxConfig.ucServerIP));
//	i+=sizeof(nayaxConfig.ucServerIP);
//	nayaxConfig.ui16ServerPort=(uint16)((inBuffer[i++])<<8);
//	nayaxConfig.ui16ServerPort+=inBuffer[i++];

//	//20190803:??Airserv????
//	MemorySet((uchar *)&nayaxConfig.ucDomainAddtion[0],0x0,sizeof(nayaxConfig.ucDomainAddtion));
//	MemoryCopy((uchar *)&nayaxConfig.ucDomainAddtion[0],(uchar *)&inBuffer[i],sizeof(nayaxConfig.ucDomainAddtion));
//	i+=sizeof(nayaxConfig.ucDomainAddtion);
//	nayaxConfig.ui16CoinSum=((uint16)inBuffer[i++])<<8;
//	nayaxConfig.ui16CoinSum=inBuffer[i++];
//	//20191212: ????????????10??
//	MemorySet((uchar *)&nayaxConfig.ucWordPrice[0],0x0,sizeof(nayaxConfig.ucWordPrice));
//	MemoryCopy((uchar *)&nayaxConfig.ucWordPrice[0],(uchar *)&inBuffer[i],sizeof(nayaxConfig.ucWordPrice));
//	i+=sizeof(nayaxConfig.ucWordPrice);

//	//??
//	nayaxConfig.ui16MinPrice=(uint16)((inBuffer[i++])<<8);
//	nayaxConfig.ui16MinPrice+=inBuffer[i++];
//	nayaxConfig.ui16MaxPrice=(uint16)((inBuffer[i++])<<8);
//	nayaxConfig.ui16MaxPrice+=inBuffer[i++];
//	adBlueConfig.ui16AdBlueLtrCoinValue[0]=nayaxConfig.ui16MinPrice;
//	adBlueConfig.ui16AdBlueLtrCoinValue[3]=nayaxConfig.ui16MaxPrice;

//	//Layout //ID:1
//	nayaxConfig.ucLayoutID=inBuffer[i++];
//	uchar currentLayoutIndex=nayaxConfig.ucLayoutID-1;
//	//Title
//	nayaxConfig.ucLayoutTitle[0]=inBuffer[i++];
//	MemoryCopy((uchar *)&nayaxConfig.ucLayoutTitle[1],(uchar *)&inBuffer[i],nayaxConfig.ucLayoutTitle[0]);
//	i+=nayaxConfig.ucLayoutTitle[0];
//	//Texts
//	uchar row=ucLayoutDesign[currentLayoutIndex][0];
//	uchar col=ucLayoutDesign[currentLayoutIndex][1];
//	for (uchar k = 0; k < row; k++)
//	{
//		for (uchar j = 0; j < col; j++)
//		{
//			nayaxConfig.ucLayoutZoneText[k][j][0]=inBuffer[i++];
//			MemoryCopy((uchar *)&nayaxConfig.ucLayoutZoneText[k][j][1],(uchar *)&inBuffer[i],nayaxConfig.ucLayoutZoneText[k][j][0]);
//			i+=nayaxConfig.ucLayoutZoneText[k][j][0];
//		}
//	}
//	//Price
//	for (uchar k = 0; k < row; k++)
//	{
//		nayaxConfig.ui16Price[k]=(uint16)((inBuffer[i++])<<8);
//		nayaxConfig.ui16Price[k]+=inBuffer[i++];
//	}
//	//Buttons
//	nayaxConfig.ucButtonCount=inBuffer[i++];
//	for (uchar k = 0; k < nayaxConfig.ucButtonCount; k++)
//	{
//		nayaxConfig.ucButtonID[k]=inBuffer[i++];
//	}
//	//20210930: ?????????
//	//????
//	nayaxConfig.ucTempValue=inBuffer[i++];

//	ucIsChangingLayout=true;
//	return 1;
}

void ProccessParameterRequest(uint8_t *dataBuffer,uint16_t currentDataLength)
{
	uint16_t bufferLength;
	
	uint8_t requestType=dataBuffer[0];
	uint16_t length=0xFFFF;
	
	//帧头
	ParameterOutBuffer[0]=CARD_FRAME_HEADER;
	ParameterOutBuffer[1]=CARD_FRAME_HEADER;
	//长度(2,3)
	//数据类型
	ParameterOutBuffer[4]=requestType+0x10;
	
	if(requestType==SET_ACCOUNT)//0x02
	{
		//减去长度和数据类型
		if(currentDataLength>=3)
		{
			currentDataLength-=3;
		}
		else
		{
			currentDataLength=0;
		}
		length=UpdateAccountConfig(dataBuffer+1,(uint8_t *)&ParameterOutBuffer[5],currentDataLength);
#ifdef USE_PARAMETER_SAVE
		ucSaveCardAccountDelayIndex=SAVE_ACCOUNT_DELAY_SECOND;
#endif
	}
	else if(requestType==SET_ADBLUE_SETTINGS)//0x09
	{
		if(currentDataLength>=3)
		{
			currentDataLength-=3;
		}
		else
		{
			currentDataLength=0;
		}
		//应答
		ParameterOutBuffer[5]=1;

		length=UpdateAdBlueConfig(dataBuffer+1,currentDataLength);
#ifdef USE_PARAMETER_SAVE
		ucSaveCardAccountDelayIndex=SAVE_FLASH_DELAY_SECOND;
#endif
	}
	else if(requestType==SET_RUN_SETTINGS)//0x07
	{
		if(currentDataLength>=3)
		{
			currentDataLength-=3;
		}
		else
		{
			currentDataLength=0;
		}
		//应答
		ParameterOutBuffer[5]=1;
		length=UpdateRunConfig(dataBuffer+1,currentDataLength);
#ifdef USE_PARAMETER_SAVE
		ucSaveCardAccountDelayIndex=SAVE_FLASH_DELAY_SECOND;
#endif
	}
	else if (requestType==GET_ACCOUNT)//0x04
	{
		length=GenerateAccountPackage(dataBuffer[1],(uint8_t *)&ParameterOutBuffer[5]);
	}
	else if (requestType==GET_ADBLUE_SETTINGS)//0x0A
	{
		length=GenerateAdBluePackage((uint8_t *)&ParameterOutBuffer[5]);
	}
	else if (requestType==GET_RUN_SETTINGS)//0x08
	{
		length=GenerateRunSettingPackage((uint8_t *)&ParameterOutBuffer[5]);
	}
	else if (requestType==GET_TRANSACTION_DATA)//0x0C
	{
		length=GenerateTransactionDataPackage((uint8_t *)&ParameterOutBuffer[5]);
	}
	else if (requestType==GET_NAYAX_SETTINGS)//0x0E
	{
		length=GenerateNayaxSettingPackage((uint8_t *)&ParameterOutBuffer[5]);
	}
	else if (requestType==SET_NAYAX_SETTINGS)//0x0D
	{
		if(currentDataLength>=3)
		{
			currentDataLength-=3;
		}
		else
		{
			currentDataLength=0;
		}
		ParameterOutBuffer[5]=1;
		length=UpdateNayaxConfig(dataBuffer+1,currentDataLength);
#ifdef USE_PARAMETER_SAVE
		ucSaveCardAccountDelayIndex=SAVE_FLASH_DELAY_SECOND;
#endif
	}
	if (length!=0xFFFF)
	{
    length+=2+1;
		ParameterOutBuffer[2]=(uint8_t)(length>>8);
		ParameterOutBuffer[3]=(uint8_t)(length);
		bufferLength=length+2+1;
		ParameterOutBuffer[bufferLength-1]=GenerateCheckSumValue((uint8_t *)&ParameterOutBuffer,bufferLength-1);
//		SendTL16C752BParameterDataBuffer((uint8_t *)&ucParameterUARTOutBuffer,bufferLength);
	}	
}

uint16_t FindParameterInBufferDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint16_t i=bufferIndex;
	uint16_t currentDataLength;
	uint8_t startIndex=0;

	do 
	{
		if (dataBuffer[i]==MAIN_FRAME_HEADER && dataBuffer[i+1]==MAIN_FRAME_HEADER)
		{
			//起始位置为长度位置
			startIndex=i+2;
			currentDataLength=((uint16_t)dataBuffer[startIndex])<<8;
			currentDataLength+=dataBuffer[startIndex+1];
			//校验位置
			if (CheckCheckSumValue(dataBuffer[startIndex+currentDataLength],(uint8_t *)&dataBuffer[i],currentDataLength+2))
			{
				*ui16CurrentBufferHeadIndex=startIndex+2;
				return currentDataLength;
			}
		}
		i++;
	} 
	while (i<bufferLength-1);
	*ui16CurrentBufferHeadIndex=i+2;
	return 0;
}


uint8_t ProccessDataInParameterBuffer(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength)
{
	uint8_t proccessStatus = FALSE;
	uint16_t ui16CurrentBufferHeadIndex=bufferIndex;
	uint16_t currentDataLength=0;
	do 
	{
		currentDataLength=FindParameterInBufferDataHead((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],ui16CurrentBufferHeadIndex,bufferLength,(uint16_t *)&ui16CurrentBufferHeadIndex);
		if(currentDataLength>0)
		{
			proccessStatus = TRUE;
			ProccessParameterRequest(dataBuffer+ui16CurrentBufferHeadIndex,currentDataLength);
			ui16CurrentBufferHeadIndex+=currentDataLength+3;
		}
		else
		{
		}
	}	
	while (currentDataLength>0);
	return proccessStatus;
}


void ProccessParameterUARTInBuffer()
{
	if (ParameterInBufferPoint.QueueLen >= PARAMETER_FRAME_MIN_LENGTH)
	{
		uint8_t proccessStatus=ProccessDataInParameterBuffer((uint8_t *)&ParameterInBuffer,0,ParameterInBufferPoint.QueueLen);
		if(proccessStatus == FALSE)
		{
			ucParameterNoResponseCount++;
			if (ucParameterNoResponseCount>=4)
			{
				ucParameterNoResponseCount=0;
				if (ParameterInBufferPoint.QueueLen>0)
				{
					MemorySet((uint8_t *)&ParameterInBuffer,0,ParameterInBufferPoint.QueueLen);
				}
				ClearQueue((typQueuePoint *)&ParameterInBufferPoint);
			}
		}
		else
		{
			ucParameterNoResponseCount=0;
			if (ParameterInBufferPoint.QueueLen > 0)
			{
				MemorySet((uint8_t *)&ParameterInBuffer,0,ParameterInBufferPoint.QueueLen);
			}
			ClearQueue((typQueuePoint *)&ParameterInBufferPoint);
		}
	}
}