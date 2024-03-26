#ifndef __MASTER_TIMER_H__
#define __MASTER_TIMER_H__

#include "gd32f30x.h"
#include "variables.h"
#include "master_pin.h"
#include "debug_usart.h"
#include "libarary.h"
#include "master_io.h"
#include "paytef_usart.h"

//Multi-pulse模式下依次输出脉冲的时间间隔1s*4
#define MULTI_PULSE_INTERVAL_COUNT			64*3
//Multi-pulse模式下依次输出ccTalk数据的时间间隔0.4*2.5
#define MULTI_PULSE_CCTALK_INTERVAL_COUNT			1*1

void TIMx_Init(void);
void TIMER2_IRQHandler(void);
void TIMER3_IRQHandler(void);
void TIMER4_IRQHandler(void);
#endif /* __TIMER1_H */
