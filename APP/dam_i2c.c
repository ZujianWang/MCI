#include "dam_i2c.h"

uint8_t ucDefaultCommandDAMBytes[6] = {0x5A,0x5A,0x02,0x02,0x00,0x00};

void Master_DAM_I2C_Init()
{
	rcu_periph_clock_enable(RCU_I2C0);
	
	gpio_init(GPIOB, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ, GPIO_PIN_6);//设置PB6,PB7
	gpio_init(GPIOB, GPIO_MODE_AF_OD, GPIO_OSPEED_50MHZ, GPIO_PIN_7);
	
	i2c_clock_config(I2C0, I2C_SPEED, I2C_DTCY_2);  // i2c时钟配置
	i2c_mode_addr_config(I2C0, I2C_I2CMODE_ENABLE, I2C_ADDFORMAT_7BITS, 0xAA);
	i2c_enable(I2C0);
}

void i2c_write_byte(uint8_t i2c_addr, uint8_t i2c_data)
{
	while(i2c_flag_get(I2C0, I2C_FLAG_I2CBSY));
	i2c_start_on_bus(I2C0);
	while(!i2c_flag_get(I2C0, I2C_FLAG_SBSEND));    // 进入主机模式
//	i2c_master_addressing(I2C0, 0x55, I2C_TRANSMITTER);
	I2C_DATA(I2C0) = 0x55;
	while(!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND));   // 判断地址发送出去
	i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);         // 清除ADDSEND位
	while(SET != i2c_flag_get(I2C0, I2C_FLAG_TBE)); // 进入数据发送状态
	i2c_data_transmit(I2C0, i2c_addr);
	while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
	i2c_data_transmit (I2C0, i2c_data);
	while(!i2c_flag_get(I2C0, I2C_FLAG_BTC));
	i2c_stop_on_bus (I2C0);
	while(I2C_CTL0(I2C0)&0x0200);
}

void Master_I2C_ReceiveData(uint8_t *data,uint8_t rxlen,uint8_t address)
{
	uint8_t i=0;
	while(i2c_flag_get(I2C0, I2C_FLAG_I2CBSY));
	i2c_start_on_bus(I2C0);
	while(!i2c_flag_get(I2C0, I2C_FLAG_SBSEND));
	i2c_master_addressing(I2C0, address, I2C_RECEIVER);
	while(!i2c_flag_get(I2C0, I2C_FLAG_ADDSEND));   // 判断地址发送出去
	i2c_flag_clear(I2C0, I2C_FLAG_ADDSEND);         // 清除ADDSEND位
	i2c_ack_config(I2C0, I2C_ACK_ENABLE);
	for(i=0;i<rxlen-1;i++)
	{
		while(!i2c_flag_get(I2C0, I2C_FLAG_RBNE));
		data[i]=i2c_data_receive(I2C0);
	}
	i2c_ack_config(I2C0, I2C_ACK_DISABLE);
	i2c_stop_on_bus(I2C0);
	while(!i2c_flag_get(I2C0, I2C_FLAG_RBNE));
	data[rxlen-1]=i2c_data_receive(I2C0);	
}


uint16_t GenerateDAMCommand()
{
	MemoryCopy((uint8_t*)&DAMOutBuffer[0], (uint8_t*)&ucDefaultCommandDAMBytes[0], sizeof(ucDefaultCommandDAMBytes));
	return sizeof(ucDefaultCommandDAMBytes);
}

void RequestSensorCommand()
{
	uint8_t i;
//	uint16_t bufferLength = 0;
//	uint16_t crcData;
//	bufferLength = GenerateDAMCommand();
//	crcData = GenerateCRC16Value((uint8_t*)&DAMOutBuffer[0], bufferLength - 2);
//	DAMOutBuffer[bufferLength - 1] = (uint8_t)(crcData >> 8);
//	DAMOutBuffer[bufferLength - 2] = crcData;
	printf("aaa\r\n");	
	
	i2c_write_byte(0x78,0x78);	
//	Master_I2C_ReceiveData(DAMInBuffer,DAM_MIN_FRAME_LEN,I2C0_OWN_ADDR);
	AddDataToQueue(CHECK_DAM_BUFFER, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
}

uint8_t FindDAMDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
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
		isSourceByteCorrect = (dataBuffer[startIndex] == DAM_FRAME_HEADER && dataBuffer[startIndex+1] == DAM_FRAME_HEADER);
		if(isSourceByteCorrect)
		{
			currentDataLength=((uint16_t)dataBuffer[startIndex + 2]);
			crcValueIndex= startIndex + currentDataLength;
			
			//长度不足，退出程序，继续等待
			if (bufferLength < crcValueIndex+2)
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
				return finalDataLength;
			}
			else
			{
#ifdef DEBUG_DAM
				printf("check  error\r\n");
#endif
			}
			currentIndex+=currentDataLength+2;
		}
	}while(currentIndex<bufferLength);	
}

void ProcessSensorData()
{
	uint8_t i;
	uint16_t currentDataLength;	
	uint16_t ui16CurrentBufferHeadIndex=0;

	uint8_t proccessStatus=FALSE;
	uint8_t SlaveResponseCommand;
	
#ifdef DEBUG_DAM
	printf("RX:");
	for(i=0;i<strlen(DAMInBuffer);i++)
	{
		uint8_t dataValue=DAMInBuffer[i];
		printf("%02x ",dataValue);
	}
	printf("\r\n");
#endif			

	if(strlen(DAMInBuffer) >= DAM_MIN_FRAME_LEN)
	{	
//		currentDataLength=FindDAMDataHead((uint8_t *)&DAMInBuffer,0,DAMInBufferPoint.QueueLen,(uint16_t *)&ui16CurrentBufferHeadIndex);
		if(currentDataLength != 0)
		{
			proccessStatus = TRUE;
		}
	}
	
	if(proccessStatus == TRUE)
	{
		SlaveResponseCommand = DAMInBuffer[ui16CurrentBufferHeadIndex+3];
		if(SlaveResponseCommand == 0x01)
		{
			SensorData[0][1] = DAMInBuffer[ui16CurrentBufferHeadIndex + 4];
			SensorData[1][1] = DAMInBuffer[ui16CurrentBufferHeadIndex + 5];
			SensorData[2][1] = DAMInBuffer[ui16CurrentBufferHeadIndex + 6];
#ifdef DEBUG_DAM
			printf("WaterPressureSensor:%d AirPressureSensor:%d SuctionSensor:%d\r\n",SensorData[0][1],SensorData[1][1],SensorData[2][1]);
#endif			
		}
		else if(SlaveResponseCommand == 0x02)
		{
#ifdef DEBUG_DAM
			printf("SlaveResponseCommand:0x02\r\n");
#endif			
		}
		else
		{
#ifdef DEBUG_DAM
		printf("Undefined SlaveResponseCommand\r\n");
#endif				
		}
	}
	
	if(proccessStatus == TRUE)
	{
		ucQuerySlaveNoResponseCount=0;
		MemorySet((uint8_t *)&DAMInBuffer,0,sizeof(DAMInBuffer));
	}
	else
	{
		ucQuerySlaveNoResponseCount++;
		if(ucQuerySlaveNoResponseCount > 10)
		{
			ucQuerySlaveNoResponseCount=0;
			MemorySet((uint8_t *)&DAMInBuffer,0,sizeof(DAMInBuffer));
			RESET_SLAVE_MCU();
#ifdef DEBUG_DAM
			printf("No response DAM\r\n");
			printf("OverTime,go to reset! \r\n");
#endif			
		}
	}
	
}

