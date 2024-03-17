#ifndef __MCI2_MASTER_IO_H__
#define __MCI2_MASTER_IO_H__

#include "gd32f30x.h"

//extern uint8_t default_coin_channel[6];
extern uint8_t COIN_CHANNEL[6];

void IO_Init(void);

void coin_channel(uint8_t *dataBuffer);








#endif /*__MCI2_MASTER_IO_H__ */
