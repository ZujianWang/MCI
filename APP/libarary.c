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
