#ifndef __MCI2_PAYTEF_H__
#define __MCI2_PAYTEF_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdint.h>
#include "televend.h"
#include "wk2124.h"
#include "master_io.h"
#include "Internal_flash.h"
#include "variables.h"
#include "libarary.h"

#define TELEVEND_HEADER								0xFA

#define TELEVEND_COMMAND_INDEX		4
#define TELEVEND_DATA_INDEX				6

static const uint8_t ucDefaultCommandBytes[14] = {0xFA,0xFA,0x00,0x0A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};

extern const uint16_t ui16DefaultPaytefOverTimeCount[];

void SendPaytefCommand(void);
void ResetPaytefUnit(void);
void ProccessPaytefUARTInBuffer(void);

#endif /*__MCI2_COIN_H__ */
