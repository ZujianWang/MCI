#ifndef __MASTER_DAM_H__
#define __MASTER_DAM_H__

#include "gd32f30x.h"
#include "spi_communication.h"
#include "libarary.h"
#include "variables.h"

#define DAM_MIN_FRAME_LEN 	9

#define DAM_FRAME_HEADER		0x5A

#define DAM_FRAME_COMMAND_DEBUG		0x01
#define DAM_FRAME_COMMAND_DAM			0x02



void RequestSensorCommand();
void ProcessSensorData();

#endif /*__MASTER_DAM_H__ */

