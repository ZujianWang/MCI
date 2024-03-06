#ifndef __LIBARARY_H__
#define __LIBARARY_H__

#include <stdint.h>
#include "variables.h"

void AddDataToQueue(uint8_t data,typQueuePoint *queuePoint,uint8_t *queue);
void ClearQueue(typQueuePoint *queuePoint);

#endif /*__LIBARARY_H__*/
