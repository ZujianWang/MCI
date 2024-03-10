/******************************************************************************/
/*****     COPYRIGHT 2024               AIRSERV MCI2.0                    *****/
/******************************************************************************/
/**
* @file             timer1.h
* @brief            实现延时
* @authors          
* @date             
* @version          V1.0
* @lastEditors:     
* @lastEditTime:    
*******************************************************************************/

#ifndef __TIMER1_H
#define __TIMER1_H

#include "gd32f30x.h"
static __IO uint32_t timer1_val;
void TIM1_Init(void);
void TIM1_DelayMs(__IO uint32_t ms);
void TIM1_ValDecrese(void);
void TIMER1_IRQHandler(void);

#endif /* __TIMER1_H */
