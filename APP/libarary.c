#include "libarary.h"

void AddDataToQueue(uint8_t data,typQueuePoint *queuePoint,uint8_t *queue)
{
	*(queue+queuePoint->Tail)=data;
	(queuePoint->Tail)++;
	(queuePoint->QueueLen)++;
	if(queuePoint->Tail>=queuePoint->Len)
	{
		queuePoint->Tail=0;
    queuePoint->QueueLen=0;
	}
}

void ClearQueue(typQueuePoint *queuePoint)
{
	queuePoint->Head=0;
	queuePoint->Tail=0;
	queuePoint->QueueLen=0;
}

uint8_t GenerateCheckSumValue(uint8_t *data,uint16_t length)
{
	uint8_t sum=0;
	uint16_t i;
	for (i=0;i<length;i++)
	{
		sum+=*data++;
	}
	return sum;
}

uint8_t CheckCheckSumValue(uint8_t checkSum,uint8_t *data,uint16_t length)
{	
	return (checkSum==GenerateCheckSumValue(data,length));

}

void MemorySet(uint8_t *destination,uint8_t data,uint16_t len)
{
	uint16_t i;
	for(i=0;i<len;i++)
	{
		*(destination+i)=data;
	}
}

void MemoryCopy(uint8_t *destination,uint8_t *source,uint16_t len)
{
	uint16_t i;
	for(i=0;i<len;i++)
	{
		*(destination+i)=*(source+i);
	}
}

uint16_t CRCforCCITT(uint16_t Crc, uint8_t _byte)
{
	uint8_t i;
	uint16_t Temp , ShortC , CurrentCRC = (uint16_t)SEED_CCITT;

	ShortC = (uint16_t)(_byte & 0x00FF);
	Temp = (uint16_t)(((Crc >> 8) ^ ShortC) << 8);
	for (i = 0; i < 8; i++)
	{
		if (((CurrentCRC ^ Temp) & 0x8000) != 0)
		{
			CurrentCRC = (uint16_t)((CurrentCRC << 1) ^ POLYNOMIAL_CCITT); // 1010.0000 0000.0001 = x^16 + x^15 + x^13 + 1
		}
		else
		{
			CurrentCRC <<= 1;
		}
		Temp <<= 1;
	}

	return (uint16_t)((Crc << 8) ^ CurrentCRC);
}
uint16_t CalculateCRCforCCITT(uint8_t * buf, uint16_t start_index, uint16_t len, uint16_t seed)
{
	uint16_t i;
	uint16_t crc = seed;

	for (i = start_index; i < start_index + len; i++)
	{
		crc = CRCforCCITT(crc,buf[i]);
	}
	return (crc);
}

uint8_t CheckCRCforCCITT(uint16_t crcValue,uint8_t *data,uint16_t startIndex,uint16_t length)
{	
	return (crcValue==CalculateCRCforCCITT(data,startIndex,length,SEED_CCITT));
}
