#ifndef __LIBARARY_H__
#define __LIBARARY_H__

#include <stdint.h>
#include "variables.h"


#define POLYNOMIAL_CCITT	0x1021 // x^16 + x^12 + x^5 + 1
#define SEED_CCITT					0

void AddDataToQueue(uint8_t data,typQueuePoint *queuePoint,uint8_t *queue);
void ClearQueue(typQueuePoint *queuePoint);
uint8_t GenerateCheckSumValue(uint8_t *data,uint16_t length);
uint8_t CheckCheckSumValue(uint8_t checkSum,uint8_t *data,uint16_t length);
void MemorySet(uint8_t *destination,uint8_t data,uint16_t len);
void MemoryCopy(uint8_t *destination,uint8_t *source,uint16_t len);
uint16_t CalculateCRCforCCITT(uint8_t * buf, uint16_t start_index, uint16_t len, uint16_t seed);
uint8_t CheckCRCforCCITT(uint16_t crcValue,uint8_t *data,uint16_t startIndex,uint16_t length);

uint16_t GenerateCRC16Value(const uint8_t *data,uint16_t ui16Length);
uint16_t StringCopy(uint8_t* destination, uint8_t* source, uint16_t len);

#endif /*__LIBARARY_H__*/
