#ifndef __MASTER_DAM_H__
#define __MASTER_DAM_H__

#include "gd32f30x.h"
#include "string.h"
#include "wk2124.h"
#include "timer.h"
#include "libarary.h"
#include "variables.h"

#define DAM_FRAME1 0x01
#define DAM_FRAME2 0x04


void SendDAMCommand(void);
void ProcessDAMInBuffer(void);

#endif /*__MASTER_DAM_H__ */

