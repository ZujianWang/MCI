/******************************************************************************/
/*****     COPYRIGHT 2024               AIRSERV MCI2.0                    *****/
/******************************************************************************/
/**
* @file             timer1.h
* @brief            
* @authors          
* @date             
* @version          V1.0
* @lastEditors:     
* @lastEditTime:    
*******************************************************************************/

#include "timer1.h"

static __IO uint32_t timer1_val = 0;

void TIM1_Init(void)
{
    timer_parameter_struct tim_struct = {0};
    
    rcu_periph_clock_enable(RCU_TIMER1);
    
    tim_struct.counterdirection = TIMER_COUNTER_UP;  // 向上计数
    tim_struct.prescaler = (120 - 1);  // 预分频：120MHz / 120 = 1MHz
    tim_struct.period = (1000 - 1);  // 周期：10 / 1MHz = 0.01ms
    
    timer_init(TIMER1, &tim_struct);
    
    nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
    nvic_irq_enable(TIMER1_IRQn, 1, 1);
    
    timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);
    timer_interrupt_enable(TIMER1, TIMER_INT_UP);

    timer_enable(TIMER1);
}

void TIM1_DelayMs(__IO uint32_t ms)
{
    timer1_val = ms;
    while(timer1_val);
}

void TIM1_ValDecrese(void)
{
    if(timer1_val) --timer1_val;
}

void TIMER1_IRQHandler(void)
{
    if(SET == timer_interrupt_flag_get(TIMER1, TIMER_INT_FLAG_UP)){
        timer_interrupt_flag_clear(TIMER1, TIMER_INT_FLAG_UP);

        TIM1_ValDecrese();
    }
}
