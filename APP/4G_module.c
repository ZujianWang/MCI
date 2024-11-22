#include "4G_module.h"

const uint16_t ui16DefaultModule4GOverTimeCount[] = {0,0,10,8,5,5,5,4,4,5,5,10,10,3,3,0};

void module_4g_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */
	rcu_periph_clock_enable(MODULE_4G_USART_RCC);
	//PC12:TX  PD2:RX
	gpio_init(MODULE_4G_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MODULE_4G_USART_TX_PIN);
	gpio_init(MODULE_4G_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, MODULE_4G_USART_RX_PIN);
	
	//配置COIN_USART的工作参数
	usart_deinit(MODULE_4G_USART);
	usart_baudrate_set(MODULE_4G_USART, 115200U);        //波特率
	usart_parity_config(MODULE_4G_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(MODULE_4G_USART, USART_WL_8BIT); //bit长度
	usart_transmit_config(MODULE_4G_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_stop_bit_set(MODULE_4G_USART, USART_STB_1BIT);   //停止位
	usart_receive_config(MODULE_4G_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(MODULE_4G_USART);
	
	usart_interrupt_enable(MODULE_4G_USART, USART_INT_RBNE);
  nvic_irq_enable(USART0_IRQn,2,0);
	
	gpio_init(MODULE_4G_PWR_EN_GPIO, GPIO_MODE_OUT_OD, GPIO_OSPEED_50MHZ, MODULE_4G_PWR_EN_PIN);
	gpio_bit_reset(MODULE_4G_PWR_EN_GPIO,MODULE_4G_PWR_EN_PIN);
}

void module_4g_send_data(const uint8_t *data,uint16_t datalen)
{
	uint32_t i = 0;
	for(i=0;i<datalen;i++)
	{
		usart_data_transmit(MODULE_4G_USART,*data++);	
		while(usart_flag_get(MODULE_4G_USART, USART_FLAG_TBE)==RESET);
	}
}

void module_4g_data_transmit(char *cmd)
{
	uint16_t tx_str;
	while(1)
	{
		tx_str = *cmd++;
		if(tx_str == 0) break;
		usart_data_transmit(USART0, tx_str);
		while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
	}
}

//4G_Module_USART接收中断
void USART0_IRQHandler(void)
{
	uint8_t temp;
	if(SET == usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(USART0, USART_INT_FLAG_RBNE);
		temp = usart_data_receive(USART0);
		AddDataToQueue(temp,(typQueuePoint *)&Module4GInBufferPoint,(uint8_t *)&Module4GInBuffer);
	}
}

uint8_t Generate4GModuleAPNCommand()
{
	//AT+QICSGP=1,1,'UNINET','','',1\r\n
	uint8_t dataLen=0,dataIndex=0;
	uint8_t apnlen=0;
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"AT+QICSGP=1,1,",strlen("AT+QICSGP=1,1,"));
	dataIndex += strlen("AT+QICSGP=1,1,");
	Module4GOutBuffer[dataIndex++] = '"';

	//M-7.23
	for(apnlen=0;apnlen<20;apnlen++)
	{
		if(runConfig.APN[apnlen]<33||126<runConfig.APN[apnlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.APN[0],apnlen);
	dataIndex += apnlen;
#ifdef DEBUG_MODULE4G			
	printf("APN:%s\r\n",runConfig.APN);
#endif	
	
	Module4GOutBuffer[dataIndex++] = '"';
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],",'','',1\r\n",strlen(",'','',1\r\n"));
	dataIndex += strlen(",'','',1\r\n");
	return dataIndex;
}

uint8_t Generate4GModuleOpenSocketCommand()
{
	uint8_t dataLen=0,dataIndex=0;
	uint8_t domainlen, portlen; 
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"AT+QIOPEN=1",strlen("AT+QIOPEN=1"));
	dataIndex += strlen("AT+QIOPEN=1");
	Module4GOutBuffer[dataIndex++] = ',';
	Module4GOutBuffer[dataIndex++] = '0';
	Module4GOutBuffer[dataIndex++] = ',';
	Module4GOutBuffer[dataIndex++] = '"';
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"TCP",strlen("TCP"));
	dataIndex += strlen("TCP");
	Module4GOutBuffer[dataIndex++] = '"';
	Module4GOutBuffer[dataIndex++] = ',';
	Module4GOutBuffer[dataIndex++] = '"';
	for(domainlen=0;domainlen<32;domainlen++)
	{
		if(runConfig.DomainAddtion[domainlen]<33||126<runConfig.DomainAddtion[domainlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.DomainAddtion[0],domainlen);
	dataIndex += domainlen;
	Module4GOutBuffer[dataIndex++] = '"';
	Module4GOutBuffer[dataIndex++] = ',';
	for(portlen=0;portlen<7;portlen++)
	{
		if(runConfig.SeverPort[portlen]<33||126<runConfig.SeverPort[portlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SeverPort[0],portlen);
	dataIndex += portlen;
	Module4GOutBuffer[dataIndex++] = ',';
	Module4GOutBuffer[dataIndex++] = '0';
	Module4GOutBuffer[dataIndex++] = ',';
	Module4GOutBuffer[dataIndex++] = '2';//透传模式
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"\r\n",strlen("\r\n"));
	dataIndex += strlen("\r\n");
	return dataIndex;
}
uint8_t Generate4GModuleSignInCommand()
{
	uint8_t dataIndex=0;
	uint8_t serialnumberlen,iplen,portlen;
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '0';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	//master Version
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",ucVersionValue[0]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = '.';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",ucVersionValue[1]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = '.';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",ucVersionValue[2]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	//connect time
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[0]);
	dataIndex += 2;
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[1]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = '-';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[2]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = '-';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[3]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ' ';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[5]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ':';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[6]);
	dataIndex += 2;		
	Module4GOutBuffer[dataIndex++] = ':';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[7]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%05d",runConfig.CoinSum);
	dataIndex += 5;
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%05d",runConfig.CardSum);
	dataIndex += 5;
	Module4GOutBuffer[dataIndex++] = ';';		
//	for(iplen=0;iplen<16;iplen++)
//	{
//		if(runConfig.SeverIP[iplen]<33||126<runConfig.SeverIP[iplen])break;
//	}
//	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SeverIP[0],iplen);//Server IP
//	dataIndex += iplen;
//	Module4GOutBuffer[dataIndex++] = ';';
	for(portlen=0;portlen<6;portlen++)
	{
		if(runConfig.SeverPort[portlen]<33||126<runConfig.SeverPort[portlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SeverPort[0],portlen);//Server PORT
	dataIndex += portlen;
	Module4GOutBuffer[dataIndex++] = '#';
	Module4GOutBuffer[dataIndex++] = '#';
	
	return dataIndex;
}
uint8_t Generate4GModuleUploadDataCommand()
{
	uint8_t i,dataIndex=0;
	uint8_t serialnumberlen;
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '1';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	for(i=0;i<6;i++)
	{
		sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%.2f",SSensorData[i]);
		dataIndex = strlen(Module4GOutBuffer);
		Module4GOutBuffer[dataIndex++] = ';';
	}
	Module4GOutBuffer[--dataIndex] = '#';
	Module4GOutBuffer[++dataIndex] = '#';
	dataIndex++;
	return dataIndex;
}
uint8_t Generate4GModuleAlarmCommand()
{
	uint8_t i,dataIndex=0;
	uint8_t serialnumberlen;
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '2';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	for(i=0;i<sizeof(Alarm);i++)
	{
		sprintf((uint8_t *)&Module4GOutBuffer[dataIndex++],"%01d",Alarm[i]);
		Module4GOutBuffer[dataIndex++] = ';';
	}
	Module4GOutBuffer[--dataIndex] = '#';
	Module4GOutBuffer[++dataIndex] = '#';
	dataIndex++;
	return dataIndex;
}
uint8_t Generate4GModuleKeepAliveCommand()
{
	uint8_t dataIndex=0;
	uint8_t serialnumberlen;
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '3';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"KEEP",strlen("KEEP"));
	dataIndex += strlen("KEEP");
	Module4GOutBuffer[dataIndex++] = '#';
	Module4GOutBuffer[dataIndex++] = '#';
	return dataIndex;
}


uint8_t GenerateSendTelevendInfoCommand()
{
	uint8_t i,dataIndex=0;
	uint8_t serialnumberlen;
	Module4GOutBuffer[dataIndex++] = '%';
	Module4GOutBuffer[dataIndex++] = '%';
	Module4GOutBuffer[dataIndex++] = '1';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	if(runConfig.DeviceType==PAYTEF)
	{
		float temp;
		for(i=0;i<ucLayoutBottonCount;i++)
		{
			temp = (float)ui16LayoutPrice[i]/100;
			sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%.2f",temp);
			dataIndex = strlen(Module4GOutBuffer);
			Module4GOutBuffer[dataIndex++] = ';';
		}
		dataIndex--;
	}
	else
	{
		if(nayaxConfig.ucLayoutID==1)
		{
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[0][1][1],nayaxConfig.ucLayoutZoneText[0][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[0][1][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[1][1][1],nayaxConfig.ucLayoutZoneText[1][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[1][1][0];
		}
		else if(nayaxConfig.ucLayoutID==2)
		{
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],nayaxConfig.ucLayoutZoneText[0][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[0][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],nayaxConfig.ucLayoutZoneText[1][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[1][0][0];
		}
		else if(nayaxConfig.ucLayoutID==3)
		{
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],nayaxConfig.ucLayoutZoneText[0][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[0][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],nayaxConfig.ucLayoutZoneText[1][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[1][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[2][0][1],nayaxConfig.ucLayoutZoneText[2][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[2][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[3][0][1],nayaxConfig.ucLayoutZoneText[3][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[3][0][0];
		}
		else if(nayaxConfig.ucLayoutID==4)
		{
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],nayaxConfig.ucLayoutZoneText[0][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[0][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],nayaxConfig.ucLayoutZoneText[1][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[1][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[2][0][1],nayaxConfig.ucLayoutZoneText[2][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[2][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[3][0][1],nayaxConfig.ucLayoutZoneText[3][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[3][0][0];
		}
		else if(nayaxConfig.ucLayoutID==5)
		{
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],nayaxConfig.ucLayoutZoneText[0][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[0][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],nayaxConfig.ucLayoutZoneText[1][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[1][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[2][0][1],nayaxConfig.ucLayoutZoneText[2][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[2][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[3][0][1],nayaxConfig.ucLayoutZoneText[3][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[3][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[4][0][1],nayaxConfig.ucLayoutZoneText[4][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[4][0][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[5][0][1],nayaxConfig.ucLayoutZoneText[5][0][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[5][0][0];
		}
		else
		{
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[0][1][1],nayaxConfig.ucLayoutZoneText[0][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[0][1][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[1][1][1],nayaxConfig.ucLayoutZoneText[1][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[1][1][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[2][1][1],nayaxConfig.ucLayoutZoneText[2][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[2][1][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[3][1][1],nayaxConfig.ucLayoutZoneText[3][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[3][1][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[4][1][1],nayaxConfig.ucLayoutZoneText[4][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[4][1][0];
			Module4GOutBuffer[dataIndex++] = ';';
			MemoryCopy((uint8_t *)&Module4GOutBuffer[dataIndex],(uint8_t *)&nayaxConfig.ucLayoutZoneText[5][1][1],nayaxConfig.ucLayoutZoneText[5][1][0]);
			dataIndex += nayaxConfig.ucLayoutZoneText[5][1][0];
		}
	}
	Module4GOutBuffer[dataIndex++] = '##';
	Module4GOutBuffer[dataIndex++] = '##';
	return dataIndex;	
}

uint8_t GenerateSendCashCommand()
{
	uint8_t dataIndex=0;
	uint8_t serialnumberlen;
	enum CashType tempCashTyp;
	uint16_t tempCoinValue=0;
	float temp=0;
	
	Module4GOutBuffer[dataIndex++] = '%';
	Module4GOutBuffer[dataIndex++] = '%';
	Module4GOutBuffer[dataIndex++] = '2';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	if(ucModule4GSubCommand == Server_SendCoin)
	{
		tempCashTyp = (uint8_t)(SendCoinDataBuffer[SendCoinDataBufferPoint.Head]>>4);
		sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%d",tempCashTyp);
		dataIndex = strlen(Module4GOutBuffer);
		Module4GOutBuffer[dataIndex++] = ';';
		tempCoinValue = u16CoinTypeValues[(SendCoinDataBuffer[SendCoinDataBufferPoint.Head]&0x0F)-1];
		temp = (float)tempCoinValue/100;
		sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%.2f",temp);
		dataIndex = strlen(Module4GOutBuffer);
		Module4GOutBuffer[dataIndex++] = ';';
	}
	else
	{
		tempCashTyp = (uint8_t)(TelevendRecordBuffer[0][TelevendRecordBufferPoint.Head]>>4);
		sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%d",tempCashTyp);
		dataIndex = strlen(Module4GOutBuffer);
		Module4GOutBuffer[dataIndex++] = ';';
		tempCoinValue = ((uint16_t)(TelevendRecordBuffer[0][TelevendRecordBufferPoint.Head]&0x0F)<<8)
			+TelevendRecordBuffer[1][TelevendRecordBufferPoint.Head];
		temp = (float)tempCoinValue/100;
		sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%.2f",temp);
		dataIndex = strlen(Module4GOutBuffer);
		Module4GOutBuffer[dataIndex++] = ';';
	}
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[0]);
	dataIndex += 2;
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[1]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = '-';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[2]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = '-';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[3]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ' ';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[5]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ':';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[6]);
	dataIndex += 2;		
	Module4GOutBuffer[dataIndex++] = ':';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",CurrentTime[7]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = '#';
	Module4GOutBuffer[dataIndex++] = '#';
	return dataIndex;	
}

uint8_t Generate4GModuleSendData()
{
	uint8_t i,dataIndex=0;
	if(ucModule4GSubCommand == Sever_SignIn)
	{
		dataIndex = Generate4GModuleSignInCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}
	else if(ucModule4GSubCommand == Sever_UploadSensorData)
	{
		dataIndex = Generate4GModuleUploadDataCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}
	else if(ucModule4GSubCommand == Sever_Alarm)
	{
		dataIndex = Generate4GModuleAlarmCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}
	else if(ucModule4GSubCommand == Server_Remote_Begin)
	{
		dataIndex = GenerateRemoteStartCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}
	else if(ucModule4GSubCommand == Server_Remote_Updata)
	{
		dataIndex = GenerateRemotePackageCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}
	else if(ucModule4GSubCommand == Server_Remote_End)
	{
		dataIndex = GenerateRemoteEndCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}	
	else if(ucModule4GSubCommand == Server_TelevendInfo)
	{
		dataIndex = GenerateSendTelevendInfoCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}	
	else if(ucModule4GSubCommand == Server_SendCoin||ucModule4GSubCommand == Server_SendCard)
	{
		dataIndex = GenerateSendCashCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}
	else
	{
		dataIndex = Generate4GModuleKeepAliveCommand();
		ucTCPConnectDelayCount = MODULE4G_TCP_KEEPALIVE_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	}
	
	return dataIndex;
}

void Proccess4GModuleCommand()
{
	uint8_t i,dataLen=0;
	uint8_t temp = Sever_KeepAlive;
	MemorySet((uint8_t*)&Module4GOutBuffer,0,sizeof(Module4GOutBuffer));

	if((ucModule4GCommand == QISEND) && processNextSubCommand)
	{
		if(Module4GCommandBufferPoint.QueueLen > 0)
		{
			i = Module4GCommandBufferPoint.Head;
			ucModule4GSubCommand = Module4GCommandBuffer[i];
		}
		else if(SendCoinDataBufferPoint.QueueLen>0||TelevendRecordBufferPoint.QueueLen>0)
		{
			if(SendCoinDataBufferPoint.QueueLen>0) ucModule4GSubCommand = Server_SendCoin;
			else ucModule4GSubCommand = Server_SendCard;
		}
		else
		{
			ClearQueue((typQueuePoint *)&Module4GCommandBufferPoint);
			MemorySet(Module4GCommandBuffer,0,sizeof(Module4GCommandBuffer));
			
			if(runConfig.Module4GContinousConnection == FALSE)
			{
				ucModule4GCommand = IDLE;
				ucModule4GSubCommand = Sever_KeepAlive;
			}
			else
			{
				ucModule4GSubCommand = Sever_KeepAlive;
			}
		}
	}
	
	if(ucModule4GCommand == IDLE)
	{
		gpio_bit_reset(MODULE_4G_PWR_EN_GPIO,MODULE_4G_PWR_EN_PIN);
#ifdef DEBUG_MODULE4G			
		printf("4G MODULE IDLE\r\n");
#endif
	}
	else if(ucModule4GCommand == QPOW)//模块电源管理
	{
		gpio_bit_set(MODULE_4G_PWR_EN_GPIO,MODULE_4G_PWR_EN_PIN);
#ifdef DEBUG_MODULE4G			
		printf("RESET 4G MODULE\r\n");
#endif		
	}
	else if(ucModule4GCommand == AT)//检查模块是否就绪
	{
#ifdef DEBUG_MODULE4G			
		printf("TX:AT\r\n");
#endif	
		module_4g_data_transmit("AT\r\n");	
	}
	else if(ucModule4GCommand == ATE0)//去除返回的相同指令
	{
#ifdef DEBUG_MODULE4G		
		printf("TX:ATE0\r\n");
#endif	
		module_4g_data_transmit("ATE0\r\n");
	}
	else if(ucModule4GCommand == CPIN)//识别sim卡
	{
#ifdef DEBUG_MODULE4G			
		printf("TX:AT+CPIN?\r\n");
#endif	
		module_4g_data_transmit("AT+CPIN?\r\n");
	}
	else if(ucModule4GCommand == CREG)//查询cs业务
	{
#ifdef DEBUG_MODULE4G			
		printf("TX:AT+CREG?\r\n");
#endif	
		module_4g_data_transmit("AT+CREG?\r\n");
	}	
	else if(ucModule4GCommand == CGREG)//查询ps业务
	{
#ifdef DEBUG_MODULE4G		
		printf("TX:AT+CGREG?\r\n");		
#endif	
		module_4g_data_transmit("AT+CGREG?\r\n");		
	}
	else if(ucModule4GCommand == QCCID)//查询QCCID
	{
#ifdef DEBUG_MODULE4G			
		printf("TX:AT+QCCID\r\n");
#endif	
		module_4g_data_transmit("AT+QCCID\r\n");
	}	
	else if(ucModule4GCommand == CSQ)//查询CSQ网络信号强度
	{
#ifdef DEBUG_MODULE4G			
		printf("TX:AT+CSQ\r\n");
#endif	
		module_4g_data_transmit("AT+CSQ\r\n");
	}
//=========================M-7.25=======================
//	else if(ucModule4GCommand == CGDCONT)//查询APN
//	{
//#ifdef DEBUG_MODULE4G		
//		printf("TX:AT+CGDCONT?\r\n");		
//#endif	
//		module_4g_data_transmit("AT+CGDCONT?\r\n");	
//	}
//=========================   =======================
	else if(ucModule4GCommand == QICSGP)//配置APN
	{
		dataLen = Generate4GModuleAPNCommand();
#ifdef DEBUG_MODULE4G	
		printf("TX:%s",Module4GOutBuffer);
#endif	
		module_4g_send_data(Module4GOutBuffer,dataLen);	
	}		
	else if(ucModule4GCommand == QIACT)//激活场景
	{
#ifdef DEBUG_MODULE4G	
		printf("TX:AT+QIACT=1\r\n");
#endif	
		module_4g_data_transmit("AT+QIACT=1\r\n");	
	}
	else if(ucModule4GCommand == QIACT2)//查询场景是否被激活
	{
#ifdef DEBUG_MODULE4G	
		printf("TX:AT+QIACT?\r\n");
#endif	
		module_4g_data_transmit("AT+QIACT?\r\n");		
	}
	else if(ucModule4GCommand == QIDEACT)//去激活场景
	{
#ifdef DEBUG_MODULE4G	
		printf("TX:AT+QIDEACT=1\r\n");
#endif	
		module_4g_data_transmit("AT+QIDEACT=1\r\n");		
	}	
	else if(ucModule4GCommand == QIOPEN)//打开Socket
	{
		dataLen = Generate4GModuleOpenSocketCommand();
#ifdef DEBUG_MODULE4G	
		printf("TX:%s\r\n",Module4GOutBuffer);
#endif	
		module_4g_send_data(Module4GOutBuffer,dataLen);
	}
	else if(ucModule4GCommand == QISEND)//发送数据
	{
		dataLen = Generate4GModuleSendData();
#ifdef DEBUG_MODULE4G	
		printf("TX:%s\r\n",Module4GOutBuffer);
#endif	
		module_4g_send_data(Module4GOutBuffer,dataLen);			
	}
	else if(ucModule4GCommand == QICLOSE)//重启4G
	{
		gpio_bit_reset(MODULE_4G_PWR_EN_GPIO,MODULE_4G_PWR_EN_PIN);
#ifdef DEBUG_MODULE4G	
		printf("Close 4G module\r\n");
#endif	
	}	
	ucModule4GCommandIndex=0;	
	if(Module4GCommandBufferPoint.QueueLen == 0)
	{
		IsConnectServer = FALSE;
	}
	
	if(ucModule4GCommand == IDLE)
	{
		if(runConfig.Module4GContinousConnection)
		{
			ucModule4GCommand++;
		}
	}	
	else if(ucModule4GCommand == QPOW)
	{
		ucModule4GCommand++;
	}
	else if(ucModule4GCommand == QICLOSE)
	{
		ucModule4GCommand = QPOW;
	}
	else
	{
		ucModule4GOverTimeCount=ui16DefaultModule4GOverTimeCount[ucModule4GCommand];
		IsProcessReceive = TRUE;
		ucTCPReceiveIndex = 0;
	}
}

uint8_t Proccess4GModuleData()
{
	uint8_t *pStart = (uint8_t *)&Module4GInBuffer[0];
	uint8_t *pEnd;
	uint8_t strtemp[3]={0};
	if(ucModule4GCommand == AT)//检查模块是否初始化成功
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "AT");
		if(pEnd == NULL)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "RDY");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong AT response 1\r\n");
#endif	
				return FALSE;
			}
			else
			{
#ifdef DEBUG_MODULE4G
			printf("process AT RDY\r\n");
#endif				
				return FALSE;
			}
		}
		pStart = pEnd+2;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "OK");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong AT response 2\r\n");
#endif		
			return FALSE;
		}
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process AT OK\r\n");
#endif
			return TRUE;
		}
	}	
	else if(ucModule4GCommand == ATE0)//去除返回的相同指令
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "ATE0");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong ATE0 response 1\r\n");
#endif	
				return FALSE;
		}
		pStart = pEnd+2;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "OK");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong ATE0 response 2\r\n");
#endif		
			return FALSE;
		}
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process ATE0 OK\r\n");
#endif
			return TRUE;
		}
	}	
	else if(ucModule4GCommand == CPIN)//检查sim卡是否可以识别
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "CPIN");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong CPIN response 1\r\n");
#endif	
				return FALSE;
		}
		pStart = pEnd+2;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "READY");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong CPIN response 2\r\n");
#endif		
			return FALSE;
		}
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process CPIN READY\r\n");
#endif
			return TRUE;
		}
	}	
	else if(ucModule4GCommand == CREG)//查询cs业务是否开通
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "CREG");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong CREG response 1\r\n");
#endif	
				return FALSE;
		}
		pStart = pEnd+2;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, ",");
		pStart = pEnd+1;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "1");
		if(pEnd == NULL)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "5");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong CREG response 2\r\n");
#endif	
				return FALSE;				
			}
			else
			{
#ifdef DEBUG_MODULE4G
				printf("process CREG OK\r\n");
#endif
				return TRUE;			
			}
		}
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process CREG OK\r\n");
#endif
			return TRUE;		
		}
	}	
	else if(ucModule4GCommand == CGREG)//查询ps业务是否开通
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "CGREG");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong CGREG response 1\r\n");
#endif	
				return FALSE;
		}
		pStart = pEnd+2;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, ",");
		pStart = pEnd+1;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "1");
		if(pEnd == NULL)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "5");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong CGREG response 2\r\n");
#endif	
				return FALSE;				
			}
			else
			{
#ifdef DEBUG_MODULE4G
				printf("process CGREG OK\r\n");
#endif
				return TRUE;			
			}
		}	
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process CGREG OK\r\n");
#endif
			return TRUE;		
		}
	}	
	else if(ucModule4GCommand == QCCID)//查询SIM卡卡号ICCID
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "QCCID");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong QCCID response\r\n");
#endif	
				return FALSE;
		}
		pStart = pEnd+1;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, ":");
		pStart = pEnd+2;
		MemoryCopy(runConfig.SerialNumber,pStart,20);
		printf("SerialNumber:%s\r\n",runConfig.SerialNumber);
		return TRUE;			
	}	
	else if(ucModule4GCommand == CSQ)//查询网络信号强度
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "CSQ");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong CSQ response\r\n");
#endif	
				return FALSE;
		}
		pStart = pEnd+1;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, ":");
		pStart = pEnd+2;
		MemoryCopy(strtemp,pStart,2);
		Signal_Strength=atoi(strtemp);
		printf("strtemp:%s\r\n",strtemp);
		printf("SignalStrength:%d\r\n",Signal_Strength);
		return TRUE;			
	}
	else if(ucModule4GCommand == QICSGP)//查询APN是否配置成功
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "OK");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong QICSGP response \r\n");
#endif	
				return FALSE;
		}	
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process QICSGP OK\r\n");
#endif
			return TRUE;		
		}
	}	
	else if(ucModule4GCommand == QIACT)//检查场景是否激活成功
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "OK");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong QIACT response 1\r\n");
#endif	
				return FALSE;
		}
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process QIACT OK\r\n");
#endif
			return TRUE;		
		}
	}		
	else if(ucModule4GCommand == QIACT2)//检查场景是否激活正确
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "QIACT");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong QIACT2 response 1\r\n");
#endif	
				return FALSE;
		}
		pStart = pEnd+2;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, ",");
		pStart = pEnd-1;
		if(*pStart != '1')
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong QIACT2 response 2\r\n");
#endif	
			return FALSE;				
		}	
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process QIACT2 OK\r\n");
#endif
			return TRUE;		
		}
	}	
	else if(ucModule4GCommand == QIDEACT)//去激活场景
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "OK");
		if(pEnd == NULL)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "ERROR");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong QIDEACT response\r\n");
#endif	
				return FALSE;
			}
			else
			{
#ifdef DEBUG_MODULE4G
				printf("process QIDEACT ERROR\r\n");
#endif
				return TRUE;		
			}
		}
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process QIDEACT OK\r\n");
#endif
			return TRUE;		
		}
	}
	else if(ucModule4GCommand == QIOPEN)//检查Socket是否打开成功
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "CONNECT");
		if(pEnd == NULL)
		{
#ifdef DEBUG_MODULE4G
			printf("Wrong QIOPEN response\r\n");
#endif	
				return FALSE;
		}
		else
		{
#ifdef DEBUG_MODULE4G
			printf("process QIOPEN OK\r\n");
#endif
			return TRUE;		
		}		
	}
	else if(ucModule4GCommand == QISEND)//处理回复ACK
	{
		if(ucModule4GSubCommand == Sever_SignIn)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "@");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong Sever_SignIn response 1\r\n");
#endif	
				return FALSE;
			}			
			pStart = pEnd+1;
			if( *pStart == '@' && *(pStart+1) == '0')
			{
				pEnd = (uint8_t*)strstr((uint8_t*)pStart, "SUC");
				if(pEnd == NULL)
				{
#ifdef DEBUG_MODULE4G
					printf("Wrong Sever_SignIn response 3\r\n");
#endif	
					return FALSE;
				}	
				else		
				{
					runConfig.CoinSum = 0;
					runConfig.CardSum = 0;
					flash_update_runconfig();
#ifdef DEBUG_MAIN
					printf("MCI SignIn Success\r\n");
#endif			
					return TRUE;
				}					
			}
			else
			{
#ifdef DEBUG_MODULE4G
					printf("Wrong Sever_SignIn response 2\r\n");
#endif	
					return FALSE;				
			}			
		}
		else if(ucModule4GSubCommand == Sever_UploadSensorData)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "@");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong Sever_UploadSensorData response 1\r\n");
#endif	
				return FALSE;
			}			
			pStart = pEnd+1;
			if( *pStart == '@' && *(pStart+1) == '1')
			{
				pEnd = (uint8_t*)strstr((uint8_t*)pStart, "SUC");
				if(pEnd == NULL)
				{
#ifdef DEBUG_MODULE4G
					printf("Wrong Sever_UploadSensorData response 3\r\n");
#endif	
					return FALSE;
				}	
				else		
				{
#ifdef DEBUG_MAIN
					printf("MCI UploadSensorData Success\r\n");
#endif			
					return TRUE;
				}					
			}
			else
			{
#ifdef DEBUG_MODULE4G
					printf("Wrong Sever_UploadSensorData response 2\r\n");
#endif	
					return FALSE;				
			}
		}
		else if(ucModule4GSubCommand == Sever_Alarm)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "@");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong Sever_Alarm response 1\r\n");
#endif	
				return FALSE;
			}			
			pStart = pEnd+1;
			if( *pStart == '@' && *(pStart+1) == '2')
			{
				pEnd = (uint8_t*)strstr((uint8_t*)pStart, "SUC");
				if(pEnd == NULL)
				{
#ifdef DEBUG_MODULE4G
					printf("Wrong Sever_Alarm response 2\r\n");
#endif	
					return FALSE;
				}	
				else		
				{
					MemorySet((uint8_t*)&Alarm,0,sizeof(Alarm));
#ifdef DEBUG_MAIN
					printf("MCI Send Alarm Success\r\n");
#endif			
					return TRUE;
				}					
			}			
		}
		else if(ucModule4GSubCommand == Server_Remote_Begin)
		{
			return processRemoteUpdataStart();
		}
		else if(ucModule4GSubCommand == Server_Remote_Updata)
		{
			return processRemoteUpdataData();
		}
		else if(ucModule4GSubCommand == Server_Remote_End)
		{
			return processRemoteUpdataEnd();
		}
		
		
		else if(ucModule4GSubCommand == Server_TelevendInfo)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "%");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong Server_TelevendInfo response 1\r\n");
#endif	
				return FALSE;
			}			
			pStart = pEnd+1;
			if( *pStart == '%' && *(pStart+1) == '1')
			{
				pEnd = (uint8_t*)strstr((uint8_t*)pStart, "SUC");
				if(pEnd == NULL)
				{
#ifdef DEBUG_MODULE4G
					printf("MCI Server_TelevendInfo Failed\r\n");
#endif	
					return FALSE;
				}	
				else		
				{
#ifdef DEBUG_MAIN
					printf("MCI Server_TelevendInfo Success\r\n");
#endif			
					return TRUE;
				}					
			}
		}
		else if(ucModule4GSubCommand == Server_SendCoin||ucModule4GSubCommand == Server_SendCard)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "%");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong Server_SendCash response 1\r\n");
#endif	
				return FALSE;
			}			
			pStart = pEnd+1;
			if( *pStart == '%' && *(pStart+1) == '2')
			{
				pEnd = (uint8_t*)strstr((uint8_t*)pStart, "SUC");
				if(pEnd == NULL)
				{
#ifdef DEBUG_MODULE4G
					printf("MCI Server_SendCash Failed\r\n");
#endif	
					return FALSE;
				}	
				else		
				{
#ifdef DEBUG_MAIN
					printf("MCI Server_SendCash Success\r\n");
#endif			
					if(ucModule4GSubCommand == Server_SendCoin)
					{
						SendCoinDataBufferPoint.Head++;
						SendCoinDataBufferPoint.QueueLen--;
						if(SendCoinDataBufferPoint.Head == SendCoinDataBufferPoint.Tail)
						{
							SendCoinDataBufferPoint.Head = 0;
							SendCoinDataBufferPoint.Tail = 0;
							SendCoinDataBufferPoint.QueueLen = 0;
							MemorySet((uint8_t *)&SendCoinDataBuffer,0,SEND_COIN_BUFFER_LENGTH);
						}
					}
					else
					{
						TelevendRecordBufferPoint.Head++;
						TelevendRecordBufferPoint.QueueLen--;
						if(TelevendRecordBufferPoint.Head == TelevendRecordBufferPoint.Tail)
						{
							TelevendRecordBufferPoint.Head = 0;
							TelevendRecordBufferPoint.Tail = 0;
							TelevendRecordBufferPoint.QueueLen = 0;
							MemorySet((uint8_t *)&TelevendRecordBuffer,0,sizeof(TelevendRecordBuffer));
						}
					}
					return TRUE;
				}					
			}
		}
		else if(ucModule4GSubCommand == Sever_KeepAlive)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "@");
			if(pEnd == NULL)
			{
#ifdef DEBUG_MODULE4G
				printf("Wrong Sever_KeepAlive response 1\r\n");
#endif	
				return FALSE;
			}			
			pStart = pEnd+1;
			if( *pStart == '@' && *(pStart+1) == '3')
			{
				pEnd = (uint8_t*)strstr((uint8_t*)pStart, "SUC");
				if(pEnd == NULL)
				{
#ifdef DEBUG_MODULE4G
					printf("Wrong Sever_KeepAlive response 2\r\n");
#endif	
					return FALSE;
				}	
				else		
				{
#ifdef DEBUG_MODULE4G
					printf("MCI Send Keepalive Success\r\n");
#endif			
					return TRUE;
				}					
			}	
		}			
	}	
	else
	{
#ifdef DEBUG_MODULE4G
			printf("Undefined Command!\r\n");
#endif	
		return FALSE;
	}	
}

void Proccess4GModuleUARTInBuffer()
{
	uint16_t i,processStatus;
	processStatus=FALSE;
	ucModule4GCommandIndex=0;

	if(Module4GInBufferPoint.QueueLen>0)
	{
#ifdef DEBUG_MODULE4G
		
		if((ucModule4GCommand == QISEND)&&(ucModule4GSubCommand == Server_Remote_Updata))
		{
			printf("Remote Updata Data\r\n");
//			printf("\r\n");
//			for(i=0;i<Module4GInBufferPoint.QueueLen;i++)
//			{
//				uint8_t dataValue=Module4GInBuffer[i];
//				if((i!=0)&&(i%32 == 0)) 
//				{
//					printf("\r\n");
//					RequestData(200);
//				}
//				printf("%02x ",dataValue);
//			}
		}
		else
		{
			for(i=0;i<Module4GInBufferPoint.QueueLen;i++)
			{
				uint8_t dataValue=Module4GInBuffer[i];
				printf("%c",dataValue);
			}
			printf("\r\n");
		}
#endif
		processStatus=Proccess4GModuleData();			
	}
	
	if(processStatus == TRUE)
	{
		if(ucModule4GCommand != QISEND)
		{
			ucModule4GCommand++;
		}
		else
		{
			if(Module4GCommandBufferPoint.QueueLen>0)
			{
				Module4GCommandBufferPoint.Head++;
				Module4GCommandBufferPoint.QueueLen--;
			}
		}
		
		if(ucModule4GSubCommand != Sever_KeepAlive)
		{
			ucModule4GCommandIndex=ucModule4GCommandCount;
		}
		else
		{
			ucModule4GCommandIndex=0;
		}
		
		processNextSubCommand = TRUE;
		IsProcessReceive = FALSE;
		ucModule4GOverTimeIndex=0;
		ClearQueue((typQueuePoint *)&Module4GInBufferPoint);
		MemorySet(Module4GInBuffer,0,sizeof(Module4GInBuffer));
	}
	else
	{
		processNextSubCommand = FALSE;
		ucModule4GOverTimeIndex++;
		IsProcessReceive = FALSE;
		ClearQueue((typQueuePoint *)&Module4GInBufferPoint);
		MemorySet(Module4GInBuffer,0,sizeof(Module4GInBuffer));
		if(ucModule4GOverTimeIndex >= ucModule4GOverTimeCount)
		{		                      
			ucModule4GCommand=QICLOSE;
			ucModule4GOverTimeIndex=0;
#ifdef DEBUG_MODULE4G
			printf("No response for 4Gcommand:%02x\r\n",ucModule4GCommand);
			printf("OverTime,go to reset 4G module!\e\n");
#endif
		}
	}
	
	if(isUpdataConfig == TRUE)
	{
		isUpdataConfig = FALSE;
		ucModule4GCommand=QICLOSE;
#ifdef DEBUG_MODULE4G
			printf("4G Config has been updated,reset 4G module!\r\n");
#endif
	}
	
}

