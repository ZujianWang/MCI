#include "master_DAM.h"

uint8_t ucDefaultCommandDAMBytes[6] = {0x5A,0x5A,0x02,0x02,0x00,0x00};

uint16_t GenerateDAMCommand()
{
	MemoryCopy((uint8_t*)&DAMOutBuffer[0], (uint8_t*)&ucDefaultCommandDAMBytes[0], sizeof(ucDefaultCommandDAMBytes));
	return sizeof(ucDefaultCommandDAMBytes);
}

void RequestSensorCommand()
{
	uint16_t bufferLength = 0;
	uint16_t crcData;
	bufferLength = GenerateDAMCommand();
	crcData = GenerateCRC16Value((uint8_t*)&DAMOutBuffer[0], bufferLength - 2);
	DAMOutBuffer[bufferLength - 1] = (uint8_t)(crcData >> 8);
	DAMOutBuffer[bufferLength - 2] = crcData;
	spi_send_data((uint8_t *)&DAMOutBuffer,bufferLength);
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
	
	if(DAMInBufferPoint.QueueLen >= DAM_MIN_FRAME_LEN)
	{
#ifdef DEBUG_DAM
		printf("RX:%d\r\n",DAMInBufferPoint.QueueLen);
		for(i=0;i<DAMInBufferPoint.QueueLen;i++)
		{
			uint8_t dataValue=DAMInBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif		

		currentDataLength=FindDAMDataHead((uint8_t *)&DAMInBuffer,0,DAMInBufferPoint.QueueLen,(uint16_t *)&ui16CurrentBufferHeadIndex);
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
#ifdef DEBUG_DAM
			printf("SlaveResponseCommand:0x01\r\n");
#endif			
		}
		else if(SlaveResponseCommand == 0x02)
		{
			SensorData[0][1] = DAMInBuffer[ui16CurrentBufferHeadIndex + 4];
			SensorData[1][1] = DAMInBuffer[ui16CurrentBufferHeadIndex + 5];
			SensorData[2][1] = DAMInBuffer[ui16CurrentBufferHeadIndex + 6];
#ifdef DEBUG_DAM
			printf("SlaveResponseCommand:0x02\r\n");
			printf("WaterPressureSensor:%d AirPressureSensor:%d SuctionSensor:%d\r\n",WaterPressureSensor,AirPressureSensor,SuctionSensor);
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
		ClearQueue((typQueuePoint *)&DAMInBufferPoint);
	}
	else
	{
		ucQuerySlaveNoResponseCount++;
		if(ucQuerySlaveNoResponseCount > 10)
		{
			ucQuerySlaveNoResponseCount=0;
			ClearQueue((typQueuePoint *)&DAMInBufferPoint);
			
#ifdef DEBUG_DAM
			printf("No response DAM\r\n");
			printf("OverTime,go to reset! \r\n");
#endif			
		}
	}
	
}

