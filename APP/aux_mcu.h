/* Copyright placeholder. */

#ifndef __MCI2_AUX_MCU_H__
#define __MCI2_AUX_MCU_H__

#include "stdint.h"

/* AUX MCU specific globals. */
struct  aux_global_vars_t {
    uint32_t     dummy;
};

int  aux_mcu_main(struct aux_global_vars_t *p_glob);

#endif /*__MCI2_AUX_MCU_H__ */

