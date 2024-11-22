#include "touchscreen.h"

void touchscreen_uartx_init(void)
{
	rcu_periph_clock_enable(TOUCHSCREEN_USART_RCC);

	gpio_init(TOUCHSCREEN_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, TOUCHSCREEN_USART_TX_PIN);
	gpio_init(TOUCHSCREEN_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, TOUCHSCREEN_USART_RX_PIN);
	//供电管脚初始化并拉高
	gpio_init(TOUCHSCREEN_POWER_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, TOUCHSCREEN_POWER_PIN);
	gpio_bit_set(TOUCHSCREEN_POWER_GPIO, TOUCHSCREEN_POWER_PIN);
	
	//配置COIN_USART的工作参数
	usart_deinit(TOUCHSCREEN_USART);
	usart_baudrate_set(TOUCHSCREEN_USART, 115200U);        //波特率
	usart_parity_config(TOUCHSCREEN_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(TOUCHSCREEN_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(TOUCHSCREEN_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(TOUCHSCREEN_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(TOUCHSCREEN_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(TOUCHSCREEN_USART);
	
	usart_interrupt_enable(TOUCHSCREEN_USART, USART_INT_RBNE);
  nvic_irq_enable(USART2_IRQn,2,1);
}

/**
*@brief: COIN_USART发送字符串
*@param data：待发送字符串指针
*@param datalen：待发送字符串长度
*@retval NONE
*/
void touchscreen_uart_send_data(const uint8_t *data,uint16_t datalen)
{
	uint32_t i = 0;
	for(i=0;i<datalen;i++)
	{
		usart_data_transmit(TOUCHSCREEN_USART, *data++);	
		while(usart_flag_get(TOUCHSCREEN_USART, USART_FLAG_TBE)==RESET);
	}
}

//TOUCHSCREEN_USART接收中断
void USART2_IRQHandler(void)
{
	uint8_t temp;
	if(SET == usart_interrupt_flag_get(USART2, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(USART2, USART_INT_FLAG_RBNE);
	}
	temp = usart_data_receive(USART2);
	AddDataToQueue(temp,(typQueuePoint *)&TouchScreenInBufferPoint,(uint8_t *)&TouchScreenInBuffer);
	timer_enable(TIMER5);
}

void SendTouchScreenData()
{
	uint8_t length=0,i=0;
	MemorySet((uint8_t *)&TouchScreenOutBuffer,0,OUT_BUFFER_LENGTH);
	
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_HEADER1;
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_HEADER2;
	i++;//长度先不填写
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_WRITE;
	//addr
	TouchScreenOutBuffer[i++] = 0x00;
	TouchScreenOutBuffer[i++] = 0x00;
	//suction pressure
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[0]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[0];
	//air pressure
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[1]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[1];
	//water pressure
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[2]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[2];
	//internal temperture
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[3]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[3];
	//external temperture 
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[4]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[4];
	//mci internal temperture 
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[5]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[5];

	//M-7.25
	//4G_Signal_Strength
	TouchScreenOutBuffer[i++] = 0x00;
	TouchScreenOutBuffer[i++] = Signal_Strength;
	
	length = i;
	TouchScreenOutBuffer[2] = length-3;
	touchscreen_uart_send_data(TouchScreenOutBuffer,length);
}

uint8_t GenerateReadDataPackage(uint8_t *buffer,uint8_t addr1,uint8_t addr2,uint8_t readWordLen)
{
	uint16_t temp=0,i=0;	
	MemorySet((uint8_t *)&TouchScreenOutBuffer,0,OUT_BUFFER_LENGTH);
	
	buffer[i++] = TOUCHSCREEN_HEADER1;
	buffer[i++] = TOUCHSCREEN_HEADER2;
	i++;//长度先空着
	buffer[i++] = TOUCHSCREEN_READ;
	
	buffer[i++] = addr1;
	buffer[i++] = addr2;
	buffer[i++] = readWordLen;
	
	buffer[2] = i-3;
	return i;
}

uint8_t GenerateScreenPackage(uint8_t ScreenCode)
{
	uint16_t temp=0,i=0;	
	MemorySet((uint8_t *)&TouchScreenOutBuffer,0,OUT_BUFFER_LENGTH);
	
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_HEADER1;
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_HEADER2;
	i++;//长度先空着
	TouchScreenOutBuffer[i++] = 0x80;
	
	TouchScreenOutBuffer[i++] = 0x03;
	TouchScreenOutBuffer[i++] = 0x00;
	TouchScreenOutBuffer[i++] = ScreenCode;
	TouchScreenOutBuffer[2] = i-3;
	return i;
}

uint8_t GenerateRunSettingPackage(uint8_t *buffer)
{
	uint16_t i=0;
	MemorySet((uint8_t *)&TouchScreenOutBuffer,0,OUT_BUFFER_LENGTH);
	
	buffer[i++] = TOUCHSCREEN_HEADER1;
	buffer[i++] = TOUCHSCREEN_HEADER2;
	i++;//长度先空着
	buffer[i++] = TOUCHSCREEN_WRITE;
	
	buffer[i++] = TOUCHSCREEN_RUNCFG1;
	buffer[i++] = TOUCHSCREEN_RUNCFG2;
	
	if(runConfig.IsDebugMode)
	{
		MemoryCopy((uint8_t *)&TouchScreenRunConfig.IsDebugMod,"YES",sizeof("YES"));
	}
	else
	{
		MemoryCopy((uint8_t *)&TouchScreenRunConfig.IsDebugMod,"NO",sizeof("NO"));
	}
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&TouchScreenRunConfig.IsDebugMod,sizeof(TouchScreenRunConfig.IsDebugMod));
	i += sizeof(TouchScreenRunConfig.IsDebugMod);
	
	
	if(runConfig.DeviceType == PAYTEF)
	{
		MemoryCopy((uint8_t *)&TouchScreenRunConfig.DeviceType,"Paytef",sizeof("Paytef"));
	}
	else
	{
		MemoryCopy((uint8_t *)&TouchScreenRunConfig.DeviceType,"Nayax",sizeof("Nayax"));
	}
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&TouchScreenRunConfig.DeviceType,sizeof(TouchScreenRunConfig.DeviceType));
	i += sizeof(TouchScreenRunConfig.DeviceType);
	
	if(runConfig.Module4GContinousConnection)
	{
		MemoryCopy((uint8_t *)&TouchScreenRunConfig.Module4GContinnousConnect,"YES",sizeof("YES"));
	}
	else
	{
		MemoryCopy((uint8_t *)&TouchScreenRunConfig.Module4GContinnousConnect,"NO",sizeof("NO"));
	}
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&TouchScreenRunConfig.Module4GContinnousConnect,sizeof(TouchScreenRunConfig.Module4GContinnousConnect));
	i += sizeof(TouchScreenRunConfig.Module4GContinnousConnect);
	
	TouchScreenRunConfig.DAMConnectTime = runConfig.DAMQueryDelaySec;
	buffer[i++]=(uint8_t)(TouchScreenRunConfig.DAMConnectTime>>8);
	buffer[i++]=(uint8_t)(TouchScreenRunConfig.DAMConnectTime);
	buffer[2] = i-3;
	return i;
}

uint8_t UpdateRunConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
	uint8_t i=0;
	uint16_t temp=0;
	
	MemoryCopy((uint8_t *)&TouchScreenRunConfig.IsDebugMod,(uint8_t *)&inBuffer[i],sizeof(TouchScreenRunConfig.IsDebugMod));
	i += sizeof(TouchScreenRunConfig.IsDebugMod);
	MemoryCopy((uint8_t *)&TouchScreenRunConfig.DeviceType,(uint8_t *)&inBuffer[i],sizeof(TouchScreenRunConfig.DeviceType));
	i += sizeof(TouchScreenRunConfig.DeviceType);
	MemoryCopy((uint8_t *)&TouchScreenRunConfig.Module4GContinnousConnect,(uint8_t *)&inBuffer[i],sizeof(TouchScreenRunConfig.Module4GContinnousConnect));
	i += sizeof(TouchScreenRunConfig.Module4GContinnousConnect);
	temp = (uint16_t)(inBuffer[i++]<<8);
	temp += (uint16_t)(inBuffer[i++]);
	
	if(TouchScreenRunConfig.IsDebugMod[0] == 'Y')
	{
		runConfig.IsDebugMode = TRUE;
	}
	else
	{
		runConfig.IsDebugMode = FALSE;
	}
	
	if(TouchScreenRunConfig.Module4GContinnousConnect[0] == 'Y')
	{
		runConfig.Module4GContinousConnection = TRUE;
	}
	else
	{
		runConfig.Module4GContinousConnection = FALSE;
	}
	
	if(TouchScreenRunConfig.DeviceType[0] == 'P')
	{
		runConfig.DeviceType = PAYTEF;
	}
	else
	{
		runConfig.DeviceType = NAYAX;
	}
		
	if(temp == 0)
	{
		runConfig.DAMQueryDelaySec = 1;
	}
	else
	{
		runConfig.DAMQueryDelaySec = temp;
	}
	
#ifdef DEBUG_PARA
	RequestData(10000);
	printf("Updata RunSetting\r\n\r\n");
	printf("IsDebugMode:%d\r\n",runConfig.IsDebugMode);
	printf("DeviceType:%d\r\n",runConfig.DeviceType);
	printf("Module4GContinousConnection:%d\r\n",runConfig.Module4GContinousConnection);
	printf("DAMQueryDelayMinute:%d\r\n",runConfig.DAMQueryDelaySec);
#endif
	
	flash_update_runconfig();
	
	if(runConfig.DeviceType != FlashConfig.DeviceType)
	{
		FlashConfig.DeviceType = runConfig.DeviceType;
		if(runConfig.DeviceType == NAYAX)
		{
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
	}

	return 1;
}

uint8_t Generate4GSettingPackage(uint8_t *buffer)
{
	uint16_t temp=0,i=0;	
	MemorySet((uint8_t *)&TouchScreenOutBuffer,0,OUT_BUFFER_LENGTH);
	
	buffer[i++] = TOUCHSCREEN_HEADER1;
	buffer[i++] = TOUCHSCREEN_HEADER2;
	i++;//长度先空着
	buffer[i++] = TOUCHSCREEN_WRITE;
	
	buffer[i++] = TOUCHSCREEN_4GCFG1;
	buffer[i++] = TOUCHSCREEN_4GCFG2;
	
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&runConfig.SerialNumber,20);
	i+=20;
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&runConfig.DomainAddtion,32);
	i+=32;
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&runConfig.SeverIP,16);
	i+=16;
	
	temp = atoi(runConfig.SeverPort);
	buffer[i++]=(uint8_t)(temp >> 8);
	buffer[i++]=(uint8_t)temp;
	
	buffer[i++]=(uint8_t)(runConfig.ConnectTime[0] >> 8);
	buffer[i++]=(uint8_t)(runConfig.ConnectTime[0]);
	buffer[i++]=(uint8_t)(runConfig.ConnectTime[1] >> 8);
	buffer[i++]=(uint8_t)(runConfig.ConnectTime[1]);
	buffer[i++]=(uint8_t)(runConfig.ConnectTime[2] >> 8);
	buffer[i++]=(uint8_t)(runConfig.ConnectTime[2]);
	buffer[i++]=0;
	buffer[i++]=runConfig.ConnectCount;
	
	//M-7.23
	MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&runConfig.APN,20);
	i+=20;
	
	buffer[2] = i-3;
	return i;
}

uint8_t Update4GConfig(uint8_t *inBuffer,uint16_t currentPackageLength)
{
	uint16_t i=0;
	uint16_t temp=0;
	
	MemoryCopy((uint8_t *)&TouchScreenRunConfig.SerialNumber[0],(uint8_t *)&inBuffer[i],20);//16
	i += 20;
	MemoryCopy((uint8_t *)&runConfig.DomainAddtion,(uint8_t *)&inBuffer[i],32);
	i += 32;
	MemoryCopy((uint8_t *)&runConfig.SeverIP[0],(uint8_t *)&inBuffer[i],16);
	i += 16;
	
	temp=(uint16_t)((inBuffer[i++])<<8);
	temp+=inBuffer[i++];
	sprintf((uint8_t *)runConfig.SeverPort,"%d",temp);
	
	temp = (uint16_t)(inBuffer[i++]<<8);
	temp += (uint16_t)inBuffer[i++];
	runConfig.ConnectTime[0] = temp;
	temp = (uint16_t)(inBuffer[i++]<<8);
	temp += (uint16_t)inBuffer[i++];
	runConfig.ConnectTime[1] = temp;
	temp = (uint16_t)(inBuffer[i++]<<8);
	temp += (uint16_t)inBuffer[i++];
	runConfig.ConnectTime[2] = temp;

	temp = (uint16_t)(inBuffer[i++]<<8);
	temp += (uint16_t)inBuffer[i++];
	runConfig.ConnectCount = temp;
	
	//M-7.23
	MemorySet((uint8_t *)&runConfig.APN[0],0,20);
	MemoryCopy((uint8_t *)&runConfig.APN[0],(uint8_t *)&inBuffer[i],20);
	i += 20;
		
#ifdef DEBUG_PARA
	RequestData(10000);
	printf("\r\nUpdata 4GSetting\r\n\r\n");
	printf("DomainAddtion:%s\r\n",runConfig.DomainAddtion);
	printf("SeverIP:%s\r\n",runConfig.SeverIP);
	printf("SeverPort:%s\r\n",runConfig.SeverPort);
	RequestData(10000);
	printf("ConnectTime:%d:%d:%d\r\n",runConfig.ConnectTime[0],runConfig.ConnectTime[1],runConfig.ConnectTime[2]);
	printf("ConnectCount:%d\r\n",runConfig.ConnectCount);
	//M-7.23
	printf("APN:%s\r\n",runConfig.APN);
#endif
	isUpdataConfig = TRUE;
	flash_update_runconfig();
	return 1;
}

uint8_t GenerateLayoutSettingPackage(uint8_t *buffer)
{
	uint8_t j;
	uint16_t temp=0,i=0;	
	MemorySet((uint8_t *)&TouchScreenOutBuffer,0,OUT_BUFFER_LENGTH);
	
	buffer[i++] = TOUCHSCREEN_HEADER1;
	buffer[i++] = TOUCHSCREEN_HEADER2;
	i++;//长度先空着
	buffer[i++] = TOUCHSCREEN_WRITE;
	
	//根据不同的ID写入touchscreen的寄存器地址
	if(nayaxConfig.ucLayoutID==1) 
	{
		buffer[i++]=TOUCHSCREEN_LAYOUT1;
		buffer[i++] = 00;
		//Title
		MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutTitle[1],24);
		i+=24;
		for(j=0;j<6;j++)
		{
			MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],10);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			buffer[i++] = (uint8_t)(nayaxConfig.Price[j]>>8);
			buffer[i++] = (uint8_t)nayaxConfig.Price[j];
		}
		//time
		for(j=0;j<4;j++)
		{
			temp = atoi(&nayaxConfig.ucLayoutZoneText[j][2][1]);
			buffer[i++] = (uint8_t)(temp>>8);
			buffer[i++] = (uint8_t)temp;
		}
	}
	else if(nayaxConfig.ucLayoutID==2) 
	{
		buffer[i++]=TOUCHSCREEN_LAYOUT2;
		buffer[i++] = 00;
		//Title
		MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutTitle[1],24);
		i+=24;
		for(j=0;j<6;j++)
		{
			MemorySet((uint8_t *)&buffer[i],0,10);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			buffer[i++] = (uint8_t)(nayaxConfig.Price[j]>>8);
			buffer[i++] = (uint8_t)nayaxConfig.Price[j];
		}
		//time
		for(j=0;j<4;j++)
		{
			temp = atoi(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			buffer[i++] = (uint8_t)(temp>>8);
			buffer[i++] = (uint8_t)temp;
		}
	}
	else if(nayaxConfig.ucLayoutID==3) 
	{
		buffer[i++]=TOUCHSCREEN_LAYOUT3;
		buffer[i++] = 00;
		//Title
		MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutTitle[1],24);
		i+=24;
		for(j=0;j<6;j++)
		{
			MemorySet((uint8_t *)&buffer[i],0,10);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			buffer[i++] = (uint8_t)(nayaxConfig.Price[j]>>8);
			buffer[i++] = (uint8_t)nayaxConfig.Price[j];
		}
		//time
		for(j=0;j<4;j++)
		{
			buffer[i++] = 0;
			buffer[i++] = 0;
		}
	}
	else if(nayaxConfig.ucLayoutID==4) 
	{
		buffer[i++]=TOUCHSCREEN_LAYOUT4;
		buffer[i++] = 00;
		//Title
		MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutTitle[1],24);
		i+=24;
		for(j=0;j<6;j++)
		{
			MemorySet((uint8_t *)&buffer[i],0,10);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			buffer[i++] = (uint8_t)(nayaxConfig.Price[j]>>8);
			buffer[i++] = (uint8_t)nayaxConfig.Price[j];
		}
		//time
		for(j=0;j<4;j++)
		{
			temp = atoi(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			buffer[i++] = (uint8_t)(temp>>8);
			buffer[i++] = (uint8_t)temp;
		}
	}
	else if(nayaxConfig.ucLayoutID==5) 
	{
		buffer[i++]=TOUCHSCREEN_LAYOUT5;
		buffer[i++] = 00;
		//Title
		MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutTitle[1],24);
		i+=24;
		for(j=0;j<6;j++)
		{
			MemorySet((uint8_t *)&buffer[i],0,10);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			buffer[i++] = (uint8_t)(nayaxConfig.Price[j]>>8);
			buffer[i++] = (uint8_t)nayaxConfig.Price[j];
		}
		//time
		for(j=0;j<4;j++)
		{
			buffer[i++] = 0;
			buffer[i++] = 0;
		}
	}
	else 
	{
		buffer[i++]=TOUCHSCREEN_LAYOUT6;
		buffer[i++] = 00;
		//Title
		MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutTitle[1],24);
		i+=24;
		for(j=0;j<6;j++)
		{
			MemoryCopy((uint8_t *)&buffer[i],(uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],10);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			buffer[i++] = (uint8_t)(nayaxConfig.Price[j]>>8);
			buffer[i++] = (uint8_t)nayaxConfig.Price[j];
		}
		//time
		for(j=0;j<4;j++)
		{
			buffer[i++] = 0;
			buffer[i++] = 0;
		}
	}
	
	buffer[2] = i-3;
	return i;
}

uint8_t UpdateNayaxConfig(uint8_t *inBuffer,uint16_t currentPackageLength,uint8_t layoutAddr)
{
	uint16_t i=0,j,temp=0;
	float temp_float=0;
	MemorySet((uint8_t *)nayaxConfig.ucLayoutTitle,0x0,sizeof(nayaxConfig.ucLayoutTitle));
	MemorySet((uint8_t *)nayaxConfig.ucLayoutZoneText,0x0,sizeof(nayaxConfig.ucLayoutZoneText));
		//根据不同的ID写入touchscreen的寄存器地址
	if(layoutAddr==TOUCHSCREEN_LAYOUT1) 
	{
		nayaxConfig.ucLayoutID = 1;
		//Title
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],(uint8_t *)&inBuffer[i],24);
		i+=24;
		nayaxConfig.ucLayoutTitle[0]=strlen(&nayaxConfig.ucLayoutTitle[1]);
		for(j=0;j<6;j++)
		{
			MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],(uint8_t *)&inBuffer[i],10);
			nayaxConfig.ucLayoutZoneText[j][0][0]=strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			nayaxConfig.Price[j] = ((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			temp_float = (float)nayaxConfig.Price[j]/100;
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][1][1],"%.2f",temp_float);
			nayaxConfig.ucLayoutZoneText[j][1][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			i+=2;
		}
		//time
		for(j=0;j<4;j++)
		{
			temp =((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][2][1],"%d%s",temp,"min");
			nayaxConfig.ucLayoutZoneText[j][2][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][2][1]);
			i+=2;
		}
	}
	else if(layoutAddr==TOUCHSCREEN_LAYOUT2) 
	{
		nayaxConfig.ucLayoutID = 2;
		//Title
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],(uint8_t *)&inBuffer[i],24);
		i+=24;
		nayaxConfig.ucLayoutTitle[0]=strlen(&nayaxConfig.ucLayoutTitle[1]);
		for(j=0;j<6;j++)
		{
//			MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],(uint8_t *)&inBuffer[i],10);
//			nayaxConfig.ucLayoutZoneText[j][0][0]=strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			nayaxConfig.Price[j] = ((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			temp_float = (float)nayaxConfig.Price[j]/100;
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],"%.2f",temp_float);
			nayaxConfig.ucLayoutZoneText[j][0][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=2;
		}
		//time
		for(j=0;j<4;j++)
		{
			temp =((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][1][1],"%d%s",temp,"min");
			nayaxConfig.ucLayoutZoneText[j][1][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			i+=2;
		}
	}
	else if(layoutAddr==TOUCHSCREEN_LAYOUT3) 
	{
		nayaxConfig.ucLayoutID = 3;
		//Title
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],(uint8_t *)&inBuffer[i],24);
		i+=24;
		nayaxConfig.ucLayoutTitle[0]=strlen(&nayaxConfig.ucLayoutTitle[1]);
		for(j=0;j<6;j++)
		{
//			MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],(uint8_t *)&inBuffer[i],10);
//			nayaxConfig.ucLayoutZoneText[j][0][0]=strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			nayaxConfig.Price[j] = ((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			temp_float = (float)nayaxConfig.Price[j]/100;
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],"%.2f",temp_float);
			nayaxConfig.ucLayoutZoneText[j][0][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=2;
		}
		//time
		for(j=0;j<4;j++)
		{
//			temp =((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
//			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][1][1],"%d%s",temp,"min");
//			nayaxConfig.ucLayoutZoneText[j][1][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			i+=2;
		}
	}
	else if(layoutAddr==TOUCHSCREEN_LAYOUT4) 
	{
		nayaxConfig.ucLayoutID = 4;
		//Title
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],(uint8_t *)&inBuffer[i],24);
		i+=24;
		nayaxConfig.ucLayoutTitle[0]=strlen(&nayaxConfig.ucLayoutTitle[1]);
		for(j=0;j<6;j++)
		{
//			MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],(uint8_t *)&inBuffer[i],10);
//			nayaxConfig.ucLayoutZoneText[j][0][0]=strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			nayaxConfig.Price[j] = ((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			temp_float = (float)nayaxConfig.Price[j]/100;
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],"%.2f",temp_float);
			nayaxConfig.ucLayoutZoneText[j][0][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=2;
		}
		//time
		for(j=0;j<4;j++)
		{
			temp =((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][1][1],"%d%s",temp,"min");
			nayaxConfig.ucLayoutZoneText[j][1][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			i+=2;
		}
	}
	else if(layoutAddr==TOUCHSCREEN_LAYOUT5) 
	{
		nayaxConfig.ucLayoutID = 5;
		//Title
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],(uint8_t *)&inBuffer[i],24);
		i+=24;
		nayaxConfig.ucLayoutTitle[0]=strlen(&nayaxConfig.ucLayoutTitle[1]);
		for(j=0;j<6;j++)
		{
//			MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],(uint8_t *)&inBuffer[i],10);
//			nayaxConfig.ucLayoutZoneText[j][0][0]=strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			nayaxConfig.Price[j] = ((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			temp_float = (float)nayaxConfig.Price[j]/100;
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],"%.2f",temp_float);
			nayaxConfig.ucLayoutZoneText[j][0][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=2;
		}
		//time
		for(j=0;j<4;j++)
		{
//			temp =((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
//			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][1][1],"%d%s",temp,"min");
//			nayaxConfig.ucLayoutZoneText[j][1][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			i+=2;
		}

	}
	else 
	{
		nayaxConfig.ucLayoutID = 6;
		//Title
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],(uint8_t *)&inBuffer[i],24);
		i+=24;
		nayaxConfig.ucLayoutTitle[0]=strlen(&nayaxConfig.ucLayoutTitle[1]);
		for(j=0;j<6;j++)
		{
			MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][0][1],(uint8_t *)&inBuffer[i],10);
			nayaxConfig.ucLayoutZoneText[j][0][0]=strlen(&nayaxConfig.ucLayoutZoneText[j][0][1]);
			i+=10;
		}
		//price
		for(j=0;j<6;j++)
		{
			nayaxConfig.Price[j] = ((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
			temp_float = (float)nayaxConfig.Price[j]/100;
			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][1][1],"%.2f",temp_float);
			nayaxConfig.ucLayoutZoneText[j][1][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			i+=2;
		}
		//time
		for(j=0;j<4;j++)
		{
//			temp =((uint16_t)inBuffer[i]<<8)+inBuffer[i+1];
//			sprintf((uint8_t *)&nayaxConfig.ucLayoutZoneText[j][1][1],"%d%s",temp,"min");
//			nayaxConfig.ucLayoutZoneText[j][1][0] = strlen(&nayaxConfig.ucLayoutZoneText[j][1][1]);
			i+=2;
		}
	}
			
#ifdef DEBUG_PARA
	RequestData(20000);
	printf("\r\nUpdate Nayax Config\r\n");
	putsNayaxSetting();
#endif
	return 1;
}

uint16_t FindScreenInBufferDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint16_t i=bufferIndex;
	uint16_t currentDataLength;
	uint8_t startIndex=0;

	do 
	{
		if (dataBuffer[i]==TOUCHSCREEN_HEADER1 && dataBuffer[i+1]==TOUCHSCREEN_HEADER2)
		{
			//起始位置为长度位置
			startIndex=i+2;
			currentDataLength=dataBuffer[startIndex];
			//校验位置
			if (TRUE||CheckCheckSumValue(dataBuffer[startIndex+currentDataLength],(uint8_t *)&dataBuffer[i],currentDataLength+2))
			{
				//返回位置为数据类型位置
				*ui16CurrentBufferHeadIndex=startIndex+1;
				return currentDataLength;
			}
		}
		i++;
	} 
	while (i<bufferLength-1);
	*ui16CurrentBufferHeadIndex=i+2;
	return 0;
}

uint8_t ProccessDataInTouchScreenBuffer(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength)
{
	uint8_t i,length=0;
	uint8_t proccessStatus=FALSE;
	uint16_t ui16CurrentBufferHeadIndex=0;
	uint16_t currentDataLength;	
	
	currentDataLength=FindScreenInBufferDataHead((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex],bufferIndex,bufferLength,(uint16_t *)&ui16CurrentBufferHeadIndex);
		
	if(currentDataLength > 0)
	{
		proccessStatus = TRUE;
		if(dataBuffer[ui16CurrentBufferHeadIndex] == TOUCHSCREEN_READ)//触摸屏点击按钮
		{
			if(dataBuffer[ui16CurrentBufferHeadIndex+2] == TOUCHSCREEN_RUNCFG_ADDR)//runCFG地址
			{
				if(dataBuffer[ui16CurrentBufferHeadIndex+5] == 0xAB)//读
				{
#ifdef DEBUG_PARA
					printf("Read RunCFG\r\n");
#endif						
					length = GenerateRunSettingPackage((uint8_t *)&TouchScreenOutBuffer[0]);
				}
				else if(dataBuffer[ui16CurrentBufferHeadIndex+5] == 0x2B)//写
				{
					length = GenerateReadDataPackage((uint8_t *)&TouchScreenOutBuffer[0],TOUCHSCREEN_RUNCFG1,TOUCHSCREEN_RUNCFG2,8);
#ifdef DEBUG_PARA
					printf("Write RunCFG\r\n");
#endif					
				}
				else
				{
#ifdef DEBUG_PARA
					printf("Undefined RunCFG Command\r\n");
#endif					
				}
			}
			else if((dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_RUNCFG1) && 
				(dataBuffer[ui16CurrentBufferHeadIndex+2] == TOUCHSCREEN_RUNCFG2))
			{
				if(currentDataLength == ((dataBuffer[ui16CurrentBufferHeadIndex+3]*2)+4))
				{
					length = TouchScreenInBuffer[ui16CurrentBufferHeadIndex+3]*2;
					UpdateRunConfig((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex+4],length);
					length = 0;
				}
				else
				{
#ifdef DEBUG_PARA
					printf("Updata RunCFG ERR\r\n");
#endif				
				}
			}
			else if(dataBuffer[ui16CurrentBufferHeadIndex+2] == TOUCHSCREEN_4GCFG_ADDR)//4GCFG地址
			{
				if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0xAB)
				{
#ifdef DEBUG_PARA
					printf("Read 4GCFG\r\n");
#endif					
					length = Generate4GSettingPackage((uint8_t *)&TouchScreenOutBuffer[0]);
				}
				else if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x2B)
				{
#ifdef DEBUG_PARA
					printf("Write 4GCFG\r\n");
#endif						
					length = GenerateReadDataPackage((uint8_t *)&TouchScreenOutBuffer[0],TOUCHSCREEN_4GCFG1,TOUCHSCREEN_4GCFG2,49);
				}
				else
				{
#ifdef DEBUG_PARA
					printf("Undefined 4G Command\r\n");
#endif					
				}
			}
			else if((dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_4GCFG1) && 
				(dataBuffer[ui16CurrentBufferHeadIndex+2] == TOUCHSCREEN_4GCFG2))
			{
				if(currentDataLength == ((dataBuffer[ui16CurrentBufferHeadIndex+3]*2)+4))
				{
					length = TouchScreenInBuffer[ui16CurrentBufferHeadIndex+3]*2;
					Update4GConfig((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex+4],length);
					length = 0;
				}
				else
				{
#ifdef DEBUG_PARA
					printf("Updata 4GCFG ERR\r\n");
#endif				
				}				
			}
			else if(dataBuffer[ui16CurrentBufferHeadIndex+2] == TOUCHSCREEN_LAYOUT_ADDR)//Layout地址
			{
				if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0xAA)//layout界面点击reset layout
				{
					nayaxConfig.ucLayoutID=NAYAX_DEFAULT_LAYOUT;
					SetDefaultLayoutScreen();
					flash_update_nayax_config();
					ResetNayaxUnit();
					length = GenerateScreenPackage(0x17);
#ifdef DEBUG_PARA
					printf("Reset Nayax Layout\r\n");
					RequestData(20000);
					putsNayaxSetting();
#endif	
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
				else if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0xAB)//layout界面点击read
				{
					uint8_t screenCode=0;
#ifdef DEBUG_PARA
					printf("Read Nayax Layout\r\n");
					putsNayaxSetting();
#endif			
					if(nayaxConfig.ucLayoutID==1) screenCode=0x10;
					else if(nayaxConfig.ucLayoutID==2) screenCode=0x11;
					else if(nayaxConfig.ucLayoutID==3) screenCode=0x12;
					else if(nayaxConfig.ucLayoutID==4) screenCode=0x13;
					else if(nayaxConfig.ucLayoutID==5) screenCode=0x14;
					else screenCode=0x15;
					//发送屏幕跳转至layout显示
					length = GenerateScreenPackage(screenCode);
					touchscreen_uart_send_data(TouchScreenOutBuffer,length);
					//发送layout显示信息
					length = GenerateLayoutSettingPackage((uint8_t *)&TouchScreenOutBuffer[0]);
				}
				else if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x10||
					TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x20||
					TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x30||
					TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x40||
					TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x50||
					TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x60)//layout界面点击save
				{
					uint8_t layoutAddr=0;
#ifdef DEBUG_PARA
					printf("Save Nayax Config\r\n");
#endif
					if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x10) 			layoutAddr=TOUCHSCREEN_LAYOUT1;
					else if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x20) 	layoutAddr=TOUCHSCREEN_LAYOUT2;
					else if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x30) 	layoutAddr=TOUCHSCREEN_LAYOUT3;
					else if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x40) 	layoutAddr=TOUCHSCREEN_LAYOUT4;
					else if(TouchScreenInBuffer[ui16CurrentBufferHeadIndex+5] == 0x50) 	layoutAddr=TOUCHSCREEN_LAYOUT5;
					else layoutAddr=TOUCHSCREEN_LAYOUT6;
					length = GenerateReadDataPackage((uint8_t *)&TouchScreenOutBuffer[0],layoutAddr,0x00,52);
				}
				else
				{
#ifdef DEBUG_PARA
					printf("Save Nayax Config ERR\r\n");
#endif					
				}
			}
			else if((dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_LAYOUT1)|| 
				(dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_LAYOUT2)||
				(dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_LAYOUT3)||
				(dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_LAYOUT4)||
				(dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_LAYOUT5)||
				(dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_LAYOUT6))//touchScreen发送layout setting
			{
				if(currentDataLength == ((dataBuffer[ui16CurrentBufferHeadIndex+3]*2)+4))
				{
					length = TouchScreenInBuffer[ui16CurrentBufferHeadIndex+3]*2;
					if(UpdateNayaxConfig((uint8_t *)&dataBuffer[ui16CurrentBufferHeadIndex+4],length,dataBuffer[ui16CurrentBufferHeadIndex+1]))
					{
						length = GenerateScreenPackage(0x16);
						flash_update_nayax_config();
						ResetNayaxUnit();
						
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
				}
				else
				{
#ifdef DEBUG_PARA
					printf("Updata Nayax Setting ERR\r\n");
#endif				
				}				
			}
			else if((dataBuffer[ui16CurrentBufferHeadIndex+1] == TOUCHSCREEN_Factory_Reset_ADDR1)&& 
					(dataBuffer[ui16CurrentBufferHeadIndex+2] == TOUCHSCREEN_Factory_Reset_ADDR2))//factory reset地址
			{
				if(dataBuffer[ui16CurrentBufferHeadIndex+5] == TOUCHSCREEN_Factory_Reset_VALUE)//factory reset
				{
#ifdef DEBUG_PARA
					printf("factory reset, please wait!!\r\n");
#endif			
					//发送屏幕跳转至界面
					length = GenerateScreenPackage(0x17);
					touchscreen_uart_send_data(TouchScreenOutBuffer,length);
					
					fmc_erase_page(FMC_WRITE_START_ADDR,FMC_WRITE_END_ADDR);//擦除系统参数：运行设置、4G设置
					fmc_erase_page(FMC_NAYAX_START_ADDR,FMC_NAYAX_END_ADDR);//擦除nayax layout
					fmc_erase_ota_pages();//擦除远程升级相关设置
					fmc_erase_otaapp_pages(APP2);//擦除已经保存的远程升级固件程序
					fmc_erase_otaapp_pages(APP3);//擦除已经保存的远程升级固件程序
					gpio_bit_reset(TOUCHSCREEN_POWER_GPIO, TOUCHSCREEN_POWER_PIN);//关闭触摸屏
					for(;;);//等待看门狗重启
				}
				else
				{
#ifdef DEBUG_PARA
					printf("factory reset value ERR\r\n");
#endif				
				}
			}
			else
			{
#ifdef DEBUG_PARA
				printf("Undefined TouchScreen Addr\r\n");
#endif
			}
		}
		else
		{
#ifdef DEBUG_PARA
			printf("Undefined TouchScreen Command\r\n");
#endif
		}
		
		if(length != 0)
		{
#ifdef DEBUG_PARA
			printf("TX:");
			for(i=0;i<length;i++)
			{
				uint8_t dataValue=TouchScreenOutBuffer[i];
				printf("%02x ",dataValue);
				if(i%50==0) RequestData(5000);
			}
			printf("\r\n");
#endif	
			touchscreen_uart_send_data(TouchScreenOutBuffer,length);
		}
	}	
	return proccessStatus;	
}

void ProcessTouchScreenUARTInBuffer()
{
	uint8_t i;
	uint8_t proccessStatus=FALSE;

	if(TouchScreenInBufferPoint.QueueLen > TOUCHSCREEN_MIN_FRAME_LEN)
	{
#ifdef DEBUG_PARA
		printf("\r\n");
		StartBar("Paramater Setting");
		printf("RX:%d\t",TouchScreenInBufferPoint.QueueLen);
		for(i=0;i<TouchScreenInBufferPoint.QueueLen;i++)
		{
			uint8_t dataValue=TouchScreenInBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif
		
		proccessStatus=ProccessDataInTouchScreenBuffer((uint8_t *)&TouchScreenInBuffer,0,TouchScreenInBufferPoint.QueueLen);		
	}
	
	ClearQueue((typQueuePoint *)&TouchScreenInBufferPoint);
#ifdef DEBUG_PARA
	RequestData(10000);
	EndBar();
	printf("\r\n");
#endif	
}
