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
//		printf("%02x ",data[i]);
	}
	i2c_ack_config(I2C0, I2C_ACK_DISABLE);
	i2c_stop_on_bus(I2C0);
	while(!i2c_flag_get(I2C0, I2C_FLAG_RBNE));
	data[rxlen-1]=i2c_data_receive(I2C0);	
//	printf("%02x\r\n",data[rxlen-1]);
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

	Master_I2C_ReceiveData(DAMInBuffer,DAM_MIN_FRAME_LEN,I2C0_OWN_ADDR);
#ifdef DEBUG_DAM
	printf("Request DAM Data\r\n");	
#endif	
	RequestData(3);
	AddDataToQueue(CHECK_DAM_BUFFER, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
}
//0x5A 0x5A 0x0B 0x01 * / / * / / * / / crc
uint8_t FindDAMDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint8_t ucCRCValue;
	uint16_t currentDataLength,crcValueIndex;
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
			crcValueIndex= startIndex + currentDataLength+2;
			
			//长度不足，退出程序，继续等待
			if (bufferLength < currentDataLength+3)
			{
#ifdef DEBUG_DAM
				printf("DAM length  error\r\n");
#endif				
				return 0;
			}
			ucCRCValue = dataBuffer[crcValueIndex];
			if(CheckCheckSumValue(ucCRCValue,(uint8_t *)&dataBuffer[startIndex],currentDataLength+2))
			{
				*ui16CurrentBufferHeadIndex=startIndex;
				//协议长度等于上述长度加上校验字节长度
        finalDataLength=currentDataLength+1;
				return finalDataLength;
			}
			else
			{
#ifdef DEBUG_DAM
				printf("DAM check  error\r\n");
#endif
			}
			currentIndex+=currentDataLength+2;
		}
		currentIndex +=2;
	}while(currentIndex<bufferLength);	
	return 0;
}

void ProcessSensorData()
{
	float temp_float=0;
	uint8_t i;
	uint16_t currentDataLength,temp=0;	
	uint16_t ui16CurrentBufferHeadIndex=0;

	uint8_t proccessStatus=FALSE;
	uint8_t SlaveResponseCommand;
	
#ifdef DEBUG_DAM
	printf("RX:");
	for(i=0;i<DAM_MIN_FRAME_LEN;i++)
	{
		uint8_t dataValue=DAMInBuffer[i];
		printf("%02x ",dataValue);
	}
	printf("\r\n");
#endif			

	currentDataLength=FindDAMDataHead((uint8_t *)&DAMInBuffer,0,DAM_MIN_FRAME_LEN,(uint16_t *)&ui16CurrentBufferHeadIndex);
	if(currentDataLength != 0)
	{
		proccessStatus = TRUE;
	}

	if(proccessStatus == TRUE)
	{
		SlaveResponseCommand = DAMInBuffer[ui16CurrentBufferHeadIndex+3];
		if(SlaveResponseCommand == 0x01)
		{
			SensorData[0][0] = DAMInBuffer[ui16CurrentBufferHeadIndex + 4];
			temp = (uint16_t)(DAMInBuffer[ui16CurrentBufferHeadIndex + 5]<<8);
			temp += DAMInBuffer[ui16CurrentBufferHeadIndex + 6];
			SSensorData[0] = (float)(temp-819)/(4095-819)*30-30;//-30~0 kpa
			if(SSensorData[0] < (-30)) SSensorData[0] = -30;
#ifdef DEBUG_DAM
			printf("SensorType:%d SuctionSensor:%.4f  ",SensorData[0][0],SSensorData[0]);
#endif				
			temp_float = SSensorData[0]*100;
			SensorData[0][1] = (int16_t)temp_float;
#ifdef DEBUG_DAM
			printf("%d\r\n",SensorData[0][1]);
#endif			
			SensorData[1][0] = DAMInBuffer[ui16CurrentBufferHeadIndex + 7];
			temp = (uint16_t)(DAMInBuffer[ui16CurrentBufferHeadIndex + 8]<<8);
			temp += DAMInBuffer[ui16CurrentBufferHeadIndex + 9];
			SSensorData[1] = (float)(temp-819)/(4095-819)*10;//0~10 bar
			if(SSensorData[1] < 0) SSensorData[1] = 0;
#ifdef DEBUG_DAM
			printf("SensorType:%d AirPressureSensor:%.4f  ",SensorData[1][0],SSensorData[1]);
#endif			
			temp_float = SSensorData[1]*100;
			SensorData[1][1] = (int16_t)temp_float;
#ifdef DEBUG_DAM
			printf("%d\r\n",SensorData[1][1]);
#endif			
			SensorData[2][0] = DAMInBuffer[ui16CurrentBufferHeadIndex + 10];
			temp = (uint16_t)(DAMInBuffer[ui16CurrentBufferHeadIndex + 11]<<8);
			temp += DAMInBuffer[ui16CurrentBufferHeadIndex + 12];
			SSensorData[2] = (float)(temp-819)/(4095-819)*200;//0~200 bar
			if(SSensorData[2] < 0) SSensorData[2] = 0;
#ifdef DEBUG_DAM
			printf("SensorType:%d WaterPressureSensor:%.4f  ",SensorData[2][0],SSensorData[2]);
#endif			
			temp_float = SSensorData[2]*100;
			SensorData[2][1] = (int16_t)temp_float;
#ifdef DEBUG_DAM
			printf("%d\r\n",SensorData[2][1]);
#endif	

			AddDataToQueue(SEND_TOUCHSREEN_DATA, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
			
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
#ifdef DEBUG_DAM
			printf("No response DAM\r\n");
			printf("OverTime,go to reset! \r\n");
#endif			
		}		
	}	
}

