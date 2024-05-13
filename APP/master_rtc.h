#ifndef __MASTER_RTC_H__
#define __MASTER_RTC_H__

#include "gd32f30x.h"
#include "parameter_spi.h"
#include "libarary.h"
#include "variables.h"

void Master_Rtc_Init();
uint8_t RTC_Get(void);
uint8_t RTC_Set(uint8_t *time);


#endif /*__MASTER_RTC_H__ */

