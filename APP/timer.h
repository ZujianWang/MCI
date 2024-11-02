#ifndef __timer_H__
#define __timer_H__

#include "gd32f30x.h"
#include "master_io.h"
#include "touchscreen.h"
#include "nayax.h"
#include "wk2124.h"
#include "libarary.h"
#include "variables.h"

static __IO uint32_t timer1_val;

void TIMx_Init(void);
void TIMER1_IRQHandler(void);
void TIMER2_IRQHandler(void);
void TIMER3_IRQHandler(void);
void TIMER4_IRQHandler(void);
void TIMER5_IRQHandler(void);
void TIMER6_IRQHandler(void);
void RequestData(__IO uint32_t ms);

#endif /* __TIMER1_H */
