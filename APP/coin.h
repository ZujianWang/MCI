#ifndef __MCI2_COIN_H__
#define __MCI2_COIN_H__

#include <stdint.h>
#include "variables.h"
#include "coin_usart.h"
#include "debug_usart.h"
#include "timer1.h"

#define COIN_MIN_FRAME_LEN					5

#define COIN_FRAME_HEADER1					0x01
#define COIN_FRAME_HEADER2					0x0B
#define COIN_FRAME_HEADER2_COMMAND	0x00
#define COIN_FRAME_HEADER3					0x02
#define COIN_FRAME_HEADER4					0x00
#define COIN_FRAME_HEADER5_COMMAND 	0xFD


#define UNKNOWN_COIN			0x00
#define TK001A						0x01
#define GB010A            0x02
#define GB020A            0x03
#define GB050A            0x04
#define GB100A            0x05
#define GB200A            0x06
#define GB010B            0x07
#define CARD							0x08

#define TK002A						0x09
#define EU010A            0x0A
#define EU020A            0x0B
#define EU050A            0x0C
#define EU100A            0x0D
#define EU200A            0x0E
#define GB010C            0x0F
#define GB100B            0x10



uint8_t GenerateCoinPackageCheckSum(uint8_t *dataBuffer,uint8_t bufferLength);
uint8_t CheckCoinPackageValid(uint8_t *dataBuffer,uint8_t bufferLength);
uint8_t FindCoinInBufferDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex);

void ProccessCoinUARTInBuffer();
void ProccessCoinCommand();
#endif /*__MCI2_COIN_H__ */
