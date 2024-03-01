/* Copyright placeholder. */

#ifndef __MCI2_MASTER_MCU_H__
#define __MCI2_MASTER_MCU_H__

#include <stdint.h>

/* Master MCU specific globals. */
struct  master_global_vars_t {
    uint32_t     dummy;
};

int  master_mcu_main(struct  master_global_vars_t *);

#endif /*__MCI2_MASTER_MCU_H__ */
