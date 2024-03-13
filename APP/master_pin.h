#ifndef __MASTER_PIN_H__
#define __MASTER_PIN_H__

#include "gd32f30x.h"

#define RELAY_CONTROL_ON 				gpio_bit_set(GPIOB, GPIO_PIN_5)
#define RELAY_CONTROL_OFF				gpio_bit_reset(GPIOB, GPIO_PIN_5)
#define RELAY_CONTROL_TOGGLE		gpio_bit_write(GPIOB, GPIO_PIN_5,(1-gpio_output_bit_get(GPIOB, GPIO_PIN_5)))





#endif /* __MASTER_PIN_H__ */
