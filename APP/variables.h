#ifndef __VARIABIES_H__
#define __VARIABIES_H__

#include <stdint.h>

#define IN_BUFFER_LENGTH 	2048
#define OUT_BUFFER_LENGTH 256

typedef struct
{
	uint16_t Head;								//环形缓冲头指针
	uint16_t Tail;								//环形缓冲尾指针    
	uint16_t QueueLen;						//环形缓冲队列长度
	uint16_t Len;									//环形缓冲长度
}typQueuePoint;


#endif /*__VARIABIES_H__ */
