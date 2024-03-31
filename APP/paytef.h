#ifndef __MCI2_PAYTEF_H__
#define __MCI2_PAYTEF_H__

#include <stdint.h>
#include "variables.h"
#include "debug_usart.h"
#include "timer1.h"
#include "libarary.h"
#include "paytef_usart.h"
#include "master_io.h"

//#define TELEVEND_MIN_ACK_LENGTH		8
#define TELEVEND_COMMAND_INDEX		4
#define TELEVEND_DATA_INDEX				6

#define Version_1_Value         0x00
#define Version_2_Value         0x00
#define Version_3_Value         0x01

#define Version_1_High				(Version_1_Value>>4)+0x30
#define Version_1_Low					(Version_1_Value &0x0F)+0x30
#define Version_2_High				(Version_2_Value>>4)+0x30
#define Version_2_Low					(Version_2_Value &0x0F)+0x30
#define Version_3_High				(Version_3_Value>>4)+0x30
#define Version_3_Low					(Version_3_Value &0x0F)+0x30

#define TELEVEND_HEADER								0xFA

extern const uint16_t ui16DefaultNayaxOverTimeCount[];

void SendPaytefCommand();
void ProccessPaytefUARTInBuffer();
void ResetNayaxUnit();


#endif /*__MCI2_COIN_H__ */
