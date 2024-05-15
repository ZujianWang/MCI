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
	if(runConfig.ucIsDebugMode && (!ucIsParameterMode))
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

	buffer[i++]=(uint8_t)(runConfig.ucIsDebugMode>>8);
	buffer[i++]=(uint8_t)(runConfig.ucIsDebugMode);
	buffer[i++]=(uint8_t)(runConfig.AdblueFlowDelaySecond>>8); 
	buffer[i++]=(uint8_t)(runConfig.AdblueFlowDelaySecond);
	buffer[i++]=(uint8_t)(runConfig.DAMQueryDelayMinute>>8);
	buffer[i++]=(uint8_t)(runConfig.DAMQueryDelayMinute);
	buffer[i++]=(uint8_t)(runConfig.TCPConnectDelaySecond>>8);
	buffer[i++]=(uint8_t)(runConfig.TCPConnectDelaySecond);
	buffer[i++]=0;
	buffer[i++]=5;
	buffer[i++]=0;
	buffer[i++]=6;
	return i;
}

uint8_t GeneratePaytefSettingPackage(uint8_t *buffer)
{
	uint16_t temp=0;
	uint16_t i=0;
	uint8_t currentLayoutIndex;
	
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&runConfig.SeralNumber,sizeof(runConfig.SeralNumber));
	i+=sizeof(runConfig.SeralNumber);

	buffer[i++]=runConfig.ConnectTime[0];
	buffer[i++]=runConfig.ConnectTime[1];
	buffer[i++]=0;

	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&runConfig.SeverIP,sizeof(runConfig.SeverIP));
	i+=sizeof(runConfig.SeverIP);
	temp = atoi(runConfig.SeverPort);
	buffer[i++]=(uint8_t)(temp>>8);
	buffer[i++]=(uint8_t)(temp);

	MemoryCopy((uint8_t *)&buffer[i],0,32);
	i+=32;

	buffer[i++]=0;//(uchar)(nayaxConfig.ui16CoinSum>>8);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16CoinSum);

	MemoryCopy((uint8_t *)&buffer[i],0,10);
	i+=10;

	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MinPrice>>8);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MinPrice);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MaxPrice>>8);
	buffer[i++]=0;//(uchar)(nayaxConfig.ui16MaxPrice);
	
	return i;
}

uint8_t UpdateRunConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
	uint8_t i=0;
	FlashConfig.ucIsDebugMode = ((uint16_t)inBuffer[i++])<<8;
	FlashConfig.ucIsDebugMode += inBuffer[i++];
	FlashConfig.AdblueFlowDelaySecond = ((uint16_t)inBuffer[4])<<8;
	FlashConfig.AdblueFlowDelaySecond += inBuffer[5];
	FlashConfig.DAMQueryDelayMinute = ((uint16_t)inBuffer[i++])<<8;
	FlashConfig.DAMQueryDelayMinute += inBuffer[i++];
	FlashConfig.TCPConnectDelaySecond = ((uint16_t)inBuffer[i++])<<8;
	FlashConfig.TCPConnectDelaySecond += inBuffer[i++];
	
#ifdef DEBUG_PARAMETER
	printf("Updata Parameter\r\n");
	printf("ucIsDebugMode:%d\r\n",FlashConfig.ucIsDebugMode);
	printf("AdblueFlowDelaySecond:%d\r\n",FlashConfig.AdblueFlowDelaySecond);
	printf("DAMQueryDelayMinute:%d\r\n",FlashConfig.DAMQueryDelayMinute);
	printf("TCPConnectDelaySecond:%d\r\n",FlashConfig.TCPConnectDelaySecond);
#endif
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

	MemoryCopy((uint8_t *)&FlashConfig.SeverIP[0],(uint8_t *)&inBuffer[i],sizeof(FlashConfig.SeverIP));
	i += sizeof(FlashConfig.SeverIP);
	temp=(uint16_t)((inBuffer[i++])<<8);
	temp+=inBuffer[i++];
	sprintf(FlashConfig.SeverPort,"%d",temp);
	
#ifdef DEBUG_PARAMETER
	printf("SeralNumber:%s\r\n",FlashConfig.SeralNumber);
	printf("ConnectTime:%d:%d:%d\r\n",FlashConfig.ConnectTime[0],FlashConfig.ConnectTime[1],FlashConfig.ConnectTime[2]);
	printf("SeverIP:%s\r\n",FlashConfig.SeverIP);
	printf("SeverPort:%s\r\n",FlashConfig.SeverPort);
#endif
	return 1;
}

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
}

