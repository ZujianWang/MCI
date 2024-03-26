/* Copyright placeholder. */

#ifndef __MCI2_MASTER_MCU_H__
#define __MCI2_MASTER_MCU_H__

#include <stdint.h>
#include "variables.h"
#include "coin.h"
#include "coin_usart.h"
#include "paytef.h"
#include "paytef_usart.h"
#include "debug_usart.h"
#include "master_timer.h"
#include "timer1.h"
#include "master_io.h"

#define DEBUG


/* Master MCU specific globals. */
struct  master_global_vars_t {
    uint32_t     dummy;
};

void master_mcu_main(struct  master_global_vars_t *);
void InitSoftWare(void);

#endif /*__MCI2_MASTER_MCU_H__ */
