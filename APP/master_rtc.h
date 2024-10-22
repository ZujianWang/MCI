#ifndef __MASTER_RTC_H__
#define __MASTER_RTC_H__

#include "gd32f30x.h"
#include "wk2124.h"
#include "ota.h"
#include "timer.h"
#include "libarary.h"
#include "variables.h"

extern void Jump_to_APP(uint32_t app_addr);


void Master_Rtc_Init(void);
uint8_t RTC_Get(void);
uint8_t RTC_Set(uint8_t *time);


#endif /*__MASTER_RTC_H__ */

