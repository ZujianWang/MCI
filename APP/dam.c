#include "dam.h"

//uint8_t ucDefauleDAMCommand[8] = {0x01,0x04,0x00,0x00,0x00,0x03,0xB0,0x0B};
//20241016 修改DAM传感器命令及传感器接口
uint8_t ucDefauleDAMCommand[8] = {0x01,0x04,0x00,0x00,0x00,0x04,0xF1,0xC9};


//uint8_t Send_DAM_Setting[] = {0x01, 0x10, 0x00, 0x84, 0x00, 0x03, 0x06, 0x00, 0x01, 0x00, 0x03, 0x00, 0x00, 0x6D, 0x7D};
//uint8_t Send_DAM_Data[8] = {0x01, 0x04, 0x00, 0x00, 0x00, 0x03, 0xB0, 0x0B};
//uint8_t Send_DAM_Bot[8] = {0x01, 0x06, 0x00, 0x85, 0x00, 0x00, 0x34, 0x6F};

void SendDAMCommand()
{
	uint16_t crcValue=0;
	MemorySet(DAMOutBuffer,0,sizeof(DAMOutBuffer));
	MemoryCopy(DAMOutBuffer,ucDefauleDAMCommand,sizeof(ucDefauleDAMCommand));
	crcValue = GenerateCRC16Value(DAMOutBuffer,6);
	DAMOutBuffer[6] = (uint8_t)(crcValue>>8);
	DAMOutBuffer[7] = (uint8_t)crcValue;
	Wk2xxxTxChars(DAM_PORT,8,DAMOutBuffer);
#ifdef DEBUG_SCREEN
	printf("\r\nQuery DAM Data!\r\n");
#endif	
}

uint8_t FindDAMDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint8_t crcValueIndex,currentIndex=bufferIndex;
	uint8_t isSourceByteCorrect=FALSE;
	uint16_t currentDataLength,crcValue,finalDataLength=0;
	currentDataLength = 0;
	do
	{
		if((dataBuffer[currentIndex] == DAM_FRAME1)&&(dataBuffer[currentIndex+1] == DAM_FRAME2))
		{
			isSourceByteCorrect = TRUE;
		}
		if(isSourceByteCorrect == TRUE)
		{
			currentDataLength = dataBuffer[currentIndex+2];
			crcValueIndex = currentIndex + currentDataLength + 3;
			crcValue = (uint16_t)(dataBuffer[crcValueIndex]<<8)+dataBuffer[crcValueIndex+1];
			if(crcValue == GenerateCRC16Value(&dataBuffer[currentIndex],currentDataLength+3))
			{
				*ui16CurrentBufferHeadIndex=currentIndex;
				finalDataLength=currentDataLength+5;
				return finalDataLength;
			}
		}
		currentIndex += 1;
	}while(currentIndex<bufferLength);
	return 0;
}

void ProcessDAMInBuffer()
{
	uint16_t i,temp=0,currentDataLength;	
	uint16_t ui16CurrentBufferHeadIndex=0;
	
#ifdef DEBUG_SCREEN
	StartBar("DAM Query");
	printf("RX:");
	for(i=0;i<ReceiveLen;i++)
	{
		temp = DAMInBuffer[i];
		printf("%02x ",temp);
	}
	printf("\r\n");
#endif	
	currentDataLength = FindDAMDataHead(DAMInBuffer,0,ReceiveLen,&ui16CurrentBufferHeadIndex);
	
	if(currentDataLength > 0)
	{
		SensorData[0] = (uint16_t)(DAMInBuffer[ui16CurrentBufferHeadIndex+3]<<8)+DAMInBuffer[ui16CurrentBufferHeadIndex+4];
		SensorData[1] = (uint16_t)(DAMInBuffer[ui16CurrentBufferHeadIndex+5]<<8)+DAMInBuffer[ui16CurrentBufferHeadIndex+6];
		//20241016 修改DAM传感器命令及传感器接口
//		SensorData[2] = (uint16_t)(DAMInBuffer[ui16CurrentBufferHeadIndex+7]<<8)+DAMInBuffer[ui16CurrentBufferHeadIndex+8];
		SensorData[2] = (uint16_t)(DAMInBuffer[ui16CurrentBufferHeadIndex+9]<<8)+DAMInBuffer[ui16CurrentBufferHeadIndex+10];
		
		SSensorData[0] = (float)(SensorData[0]-819)/(4095-819)*30-30;//-30~0 kpa
		if(SSensorData[0] < (-30)) SSensorData[0] = -30;
		SensorData[0] = (int16_t)(SSensorData[0]*100);
		SSensorData[1] = (float)(SensorData[1]-819)/(4095-819)*10;//0~10 bar
		if(SSensorData[1] < 0) SSensorData[1] = 0;
		SensorData[1] = (int16_t)(SSensorData[1]*100);
		SSensorData[2] = (float)(SensorData[2]-819)/(4095-819)*200;//0~200 bar
		if(SSensorData[2] < 0) SSensorData[2] = 0;
		SensorData[2] = (int16_t)(SSensorData[2]*100);
		
#ifdef DEBUG_SCREEN
		printf("SensorData1:%.2f\t%d\r\n",SSensorData[0],SensorData[0]);
		printf("SensorData1:%.2f\t%d\r\n",SSensorData[1],SensorData[1]);
		printf("SensorData2:%.2f\t%d\r\n",SSensorData[2],SensorData[2]);
		EndBar();
#endif	
	}
	else
	{
#ifdef DEBUG_SCREEN
		printf("Process DAM Data ERR!\r\n");
		EndBar();
#endif
	}	
}
