#include "parameter_spi.h"

void SPICommunicationInit()
{
	spi_parameter_struct spi_init_struct;

	rcu_periph_clock_enable(MSPI2_SSPI1_M_GPIO_RCC);
	rcu_periph_clock_enable(RCU_SPI1);
	rcu_periph_clock_enable(RCU_AF);

	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_SCK_PIN);
	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_MOSI_PIN);		
	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_MISO_PIN);
	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_NSS_PIN);

	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_MASTER;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_HIGH_PH_2EDGE;
	spi_init_struct.nss                  = SPI_NSS_HARD;
	spi_init_struct.prescale             = SPI_PSC_256;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(MASTER_COM_SPI, &spi_init_struct);

	spi_ti_mode_enable(MASTER_COM_SPI);
	spi_enable(MASTER_COM_SPI);	
	
	nvic_irq_enable(SPI1_IRQn, 2, 2);
}

uint8_t spi_receive_send_byte(uint8_t data)
{
	spi_i2s_data_transmit(SPI1, data);
	while(spi_i2s_flag_get(SPI1, SPI_FLAG_TBE) == RESET);
	while(spi_i2s_flag_get(SPI1, SPI_FLAG_TRANS) == SET);
	return spi_i2s_data_receive(SPI1);
}

void spi_receive_send_data(uint8_t *sendData,uint16_t datalen)
{
	uint8_t temp;
	uint32_t i = 0;
	
	for(i=0;i<datalen;i++)
	{
		ParameterInBuffer[i] = spi_receive_send_byte(*sendData++);	
	}
}

int fputc(int ch, FILE *f)
{
//	if(ucIsDebugMode)
	{
//		spi_i2s_data_transmit(SPI1, (uint8_t)ch);
//		while(spi_i2s_flag_get(SPI1, SPI_FLAG_TBE) == RESET);
		usart_data_transmit(DEBUG_USART, (uint8_t)ch);
		while(RESET == usart_flag_get(DEBUG_USART, USART_FLAG_TBE));
		return ch;
	}
}

void debug_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	
	rcu_periph_clock_enable(DEBUG_USART_RCC);
	rcu_periph_clock_enable(DEBUG_USART_RX_RCC);
	//PA2:TX  PA3:RX
	gpio_init(DEBUG_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, DEBUG_USART_TX_PIN);
	gpio_init(DEBUG_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ,DEBUG_USART_RX_PIN);
	//配置DEBUG_USART的工作参数
	usart_deinit(DEBUG_USART);
	usart_baudrate_set(DEBUG_USART, 115200U);        //波特率
	usart_parity_config(DEBUG_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(DEBUG_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(DEBUG_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(DEBUG_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(DEBUG_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(DEBUG_USART);
}

uint8_t GenerateRunSettingPackage(uint8_t *buffer)
{
	uint16_t i=0;

	buffer[i++]=0;//(uint8_t)(runConfig.ui16NormalTouchlessCardValue>>8);
	buffer[i++]=1;//(uint8_t)(runConfig.ui16NormalTouchlessCardValue);
	buffer[i++]=(uint8_t)(MULTI_PULSE_INTERVAL_COUNT>>8);//(uint8_t)(runConfig.ui16AdBlueFlowDelayCount>>8); paytef delay count
	buffer[i++]=(uint8_t)MULTI_PULSE_INTERVAL_COUNT;		//(uint8_t)(runConfig.ui16AdBlueFlowDelayCount);
	buffer[i++]=(uint8_t)(TELEVEND_CMD_DELAY>>8);				//(uint8_t)(runConfig.ui16ContinuousOutPutDelayCount>>8);
	buffer[i++]=(uint8_t)TELEVEND_CMD_DELAY;				//(uint8_t)(runConfig.ui16ContinuousOutPutDelayCount);
	buffer[i++]=0;				//(uint8_t)(runConfig.ui16CurrentAdBluePulseFactor>>8);
	buffer[i++]=4;				//(uint8_t)(runConfig.ui16CurrentAdBluePulseFactor);
	buffer[i++]=0;				//(uint8_t)(runConfig.ui16DefaultPulse>>8);
	buffer[i++]=5;				//(uint8_t)(runConfig.ui16DefaultPulse);
	buffer[i++]=0;//(uint8_t)(runConfig.ui16OnePulsePrice>>8);
	buffer[i++]=6;//(uint8_t)(runConfig.ui16OnePulsePrice);
	return i;
}

uint8_t GeneratePaytefSettingPackage(uint8_t *buffer)
{
	uint16_t temp=0;
	uint16_t i=0;
	uint8_t currentLayoutIndex;
	
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&Module4GConfig.SeralNumber,sizeof(Module4GConfig.SeralNumber));
	i+=sizeof(Module4GConfig.SeralNumber);

	buffer[i++]=Module4GConfig.ConnectTime[0];
	buffer[i++]=Module4GConfig.ConnectTime[1];
	buffer[i++]=0;

	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&Module4GConfig.SeverIP,sizeof(Module4GConfig.SeverIP));
	i+=sizeof(Module4GConfig.SeverIP);
	temp = atoi(Module4GConfig.SeverPort);
	buffer[i++]=(uint8_t)(temp>>8);
	buffer[i++]=(uint8_t)(temp);

	MemoryCopy((uint8_t *)&buffer[i],0,32);
	i+=32;

	buffer[i++]=0;//(uchar)(nayaxConfig.ui16CoinSum>>8);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16CoinSum);

//	MemoryCopy((uchar *)&buffer[i],(uchar *)&nayaxConfig.ucWordPrice,sizeof(nayaxConfig.ucWordPrice));
//	i+=sizeof(nayaxConfig.ucWordPrice);
	MemoryCopy((uint8_t *)&buffer[i],0,10);
	i+=10;

	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MinPrice>>8);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MinPrice);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MaxPrice>>8);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MaxPrice);
	
	//Layout //ID:1
//	buffer[i++]=0;//nayaxConfig.ucLayoutID;
//	currentLayoutIndex=nayaxConfig.ucLayoutID-1;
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
//	buffer[i++] = 0;
	return i;
}

uint8_t UpdateRunConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
	uint8_t i=0;
	FlashConfig.PluseDelayCount = ((uint16_t)inBuffer[2])<<8;
	FlashConfig.PluseDelayCount += inBuffer[3];
	FlashConfig.PaytefPluseContinuousCount = ((uint16_t)inBuffer[4])<<8;
	FlashConfig.PaytefPluseContinuousCount += inBuffer[5];
	
#ifdef DEBUG_PARAMETER
	printf("Updata Parameter\r\n");
	printf("PluseDelayCount:%d\r\n",FlashConfig.PluseDelayCount);
	printf("PaytefPluseContinuousCount:%d\r\n",FlashConfig.PaytefPluseContinuousCount);
#endif
	
//	runConfig.ui16NormalTouchlessCardValue=((uint16_t)inBuffer[i++])<<8;
//	runConfig.ui16NormalTouchlessCardValue+=inBuffer[i++];
//	runConfig.ui16AdBlueFlowDelayCount=((uint16_t)inBuffer[i++])<<8;
//	runConfig.ui16AdBlueFlowDelayCount+=inBuffer[i++];
//	runConfig.ui16ContinuousOutPutDelayCount=((uint16_t)inBuffer[i++])<<8;
//	runConfig.ui16ContinuousOutPutDelayCount+=inBuffer[i++];
//	runConfig.ui16CurrentAdBluePulseFactor=((uint16_t)inBuffer[i++])<<8;
//	runConfig.ui16CurrentAdBluePulseFactor+=inBuffer[i++];
//	runConfig.ui16DefaultPulse=((uint16_t)inBuffer[i++])<<8;
//	runConfig.ui16DefaultPulse=inBuffer[i++];
//	runConfig.ui16OnePulsePrice=((uint16_t)inBuffer[i++])<<8;
//	runConfig.ui16OnePulsePrice=inBuffer[i++];
//	runConfig.ui16DefaultVolume=((uint16_t)inBuffer[i++])<<8;
//	runConfig.ui16DefaultVolume=inBuffer[i++];
//	ui16TouchlessCardValue=runConfig.ui16NormalTouchlessCardValue;
	return 1;
}

uint8_t UpdatePaytefConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
	uint16_t i=0;
	uint16_t temp=0;
	
	MemoryCopy((uint8_t *)&FlashConfig.SeralNumber[0],(uint8_t *)&inBuffer[i],sizeof(FlashConfig.SeralNumber));//16
	i += sizeof(FlashConfig.SeralNumber);
	
	
	FlashConfig.ConnectTime[0] = inBuffer[i++];
	FlashConfig.ConnectTime[1] = inBuffer[i++];
	FlashConfig.ConnectTime[2] = inBuffer[i++];
	
//	MemoryCopy((uint8_t *)&FlashConfig.ConnectTime[0],(uint8_t *)&inBuffer[i],sizeof(FlashConfig.ConnectTime));//6
//	i += sizeof(FlashConfig.ConnectTime);
	MemoryCopy((uint8_t *)&FlashConfig.SeverIP[0],(uint8_t *)&inBuffer[i],sizeof(FlashConfig.SeverIP));
	i += sizeof(FlashConfig.SeverIP);
	temp=(uint16_t)((inBuffer[i++])<<8);
	temp+=inBuffer[i++];
	sprintf(FlashConfig.SeverPort,"%d",temp);

	
	printf("SeralNumber:%s\r\n",FlashConfig.SeralNumber);
	printf("ConnectTime:%d:%d:%d\r\n",FlashConfig.ConnectTime[0],FlashConfig.ConnectTime[1],FlashConfig.ConnectTime[2]);
	printf("SeverIP:%s\r\n",FlashConfig.SeverIP);
	printf("SeverPort:%s\r\n",FlashConfig.SeverPort);
	
	
	
	
	
	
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
	return 1;
}

/*============================暂时无用=========================================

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

=============================================================*/



void ProccessParameterRequest(uint8_t *dataBuffer,uint16_t currentDataLength)
{
	uint8_t i;
	uint16_t bufferLength;
	
	uint8_t requestType=dataBuffer[0];
	uint16_t length=0xFFFF;
	
	//帧头
	ParameterOutBuffer[0]=CARD_FRAME_HEADER;
	ParameterOutBuffer[1]=CARD_FRAME_HEADER;
	//长度(2,3)
	//数据类型
	ParameterOutBuffer[4]=requestType+0x10;

	if (requestType==GET_RUN_SETTINGS)//0x08
	{
		length=GenerateRunSettingPackage((uint8_t *)&ParameterOutBuffer[5]);
	}
	else if (requestType==GET_NAYAX_SETTINGS)//0x0E
	{
		length=GeneratePaytefSettingPackage((uint8_t *)&ParameterOutBuffer[5]);
	}
	else	if(requestType==SET_RUN_SETTINGS)//0x07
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
		length=UpdatePaytefConfig(dataBuffer+1,currentDataLength);
#ifdef USE_PARAMETER_SAVE
		ucSaveCardAccountDelayIndex=SAVE_FLASH_DELAY_SECOND;
#endif
	}
	
/*========================暂时无用==================================
//	else if(requestType==SET_ACCOUNT)//0x02
//	{
//		//减去长度和数据类型
//		if(currentDataLength>=3)
//		{
//			currentDataLength-=3;
//		}
//		else
//		{
//			currentDataLength=0;
//		}
//		length=UpdateAccountConfig(dataBuffer+1,(uint8_t *)&ParameterOutBuffer[5],currentDataLength);
//#ifdef USE_PARAMETER_SAVE
//		ucSaveCardAccountDelayIndex=SAVE_ACCOUNT_DELAY_SECOND;
//#endif
//	}
//	else if(requestType==SET_ADBLUE_SETTINGS)//0x09
//	{
//		if(currentDataLength>=3)
//		{
//			currentDataLength-=3;
//		}
//		else
//		{
//			currentDataLength=0;
//		}
//		//应答
//		ParameterOutBuffer[5]=1;

//		length=UpdateAdBlueConfig(dataBuffer+1,currentDataLength);
//#ifdef USE_PARAMETER_SAVE
//		ucSaveCardAccountDelayIndex=SAVE_FLASH_DELAY_SECOND;
//#endif
//	}
//	else if (requestType==GET_ACCOUNT)//0x04
//	{
//		length=GenerateAccountPackage(dataBuffer[1],(uint8_t *)&ParameterOutBuffer[5]);
//	}
//	else if (requestType==GET_ADBLUE_SETTINGS)//0x0A
//	{
//		length=GenerateAdBluePackage((uint8_t *)&ParameterOutBuffer[5]);
//	}
//	else if (requestType==GET_TRANSACTION_DATA)//0x0C
//	{
//		length=GenerateTransactionDataPackage((uint8_t *)&ParameterOutBuffer[5]);
//	}
==========================================================================*/
	if (length!=0xFFFF)
	{
    length+=2+1;
		ParameterOutBuffer[2]=(uint8_t)(length>>8);
		ParameterOutBuffer[3]=(uint8_t)(length);
		bufferLength=length+2+1;
		ParameterOutBuffer[bufferLength-1]=GenerateCheckSumValue((uint8_t *)&ParameterOutBuffer,bufferLength-1);
		spi_receive_send_data(ParameterOutBuffer,bufferLength);
#ifdef DEBUG_PARAMETER
		printf("TX:");
		for(i=0;i<bufferLength;i++)
		{
			uint8_t dataValue=ParameterOutBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif			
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
				//返回位置为数据类型位置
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

	currentDataLength=FindParameterInBufferDataHead((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],ui16CurrentBufferHeadIndex,bufferLength,(uint16_t *)&ui16CurrentBufferHeadIndex);
#ifdef DEBUG_PARAMETER
	printf("currentDataLength:%d\r\n",currentDataLength);
#endif		
	if(currentDataLength>0)
	{
		proccessStatus = TRUE;
		ProccessParameterRequest(dataBuffer+ui16CurrentBufferHeadIndex,currentDataLength);
		ui16CurrentBufferHeadIndex+=currentDataLength+3;
	}
	else
	{
		proccessStatus = FALSE;
	}
	return proccessStatus;
}

void ProccessParameterUARTInBuffer()
{
	uint8_t i;
	uint8_t proccessStatus = FALSE;
	
	if(ucIsParameterMode == 1)
	{
		spi_receive_send_data(ucDefaultKeepAlive,ucParameterDataLen);
		ucIsParameterMode = 0;
	}	
	
#ifdef DEBUG_PARAMETER
	printf("RX:");
	for(i=0;i<ucParameterDataLen;i++)
	{
		uint8_t dataValue=ParameterInBuffer[i];
		printf("%02x ",dataValue);
	}
	printf("\r\n");
#endif		
	
	proccessStatus=ProccessDataInParameterBuffer((uint8_t *)&ParameterInBuffer,0,ucParameterDataLen);
	if(proccessStatus == FALSE)
	{
		ucParameterNoResponseCount++;
		if (ucParameterNoResponseCount>=5)
		{
			ucParameterNoResponseCount=0;
			MemorySet((uint8_t *)&ParameterInBuffer,0,sizeof(ParameterInBuffer));
			RESET_SLAVE_MCU();
#ifdef DEBUG_PARAMETER
			printf("OverTime,RESET Slavr MCU\r\n");
#endif						
		}
	}
	else
	{
		ucParameterNoResponseCount=0;
		MemorySet((uint8_t *)&ParameterInBuffer,0,sizeof(ParameterInBuffer));
	}
	ucIsDebugMode = TRUE;
}

