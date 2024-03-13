#include "master_io.h"


void IO_Init(void)
{
	rcu_periph_clock_enable(GPIOA);
	rcu_periph_clock_enable(GPIOB);
	rcu_periph_clock_enable(GPIOC);
	rcu_periph_clock_enable(GPIOD);
	rcu_periph_clock_enable(GPIOE);
	rcu_periph_clock_enable(GPIOF);
	rcu_periph_clock_enable(GPIOG);
}



