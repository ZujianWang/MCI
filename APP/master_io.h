#ifndef __MCI2_MASTER_IO_H__
#define __MCI2_MASTER_IO_H__

#include "gd32f30x.h"
#include "stdio.h"
#include "string.h"
#include "variables.h"
#include "libarary.h"
#include "parameter_spi.h"

#define RELAY_CONTROL_ON 				gpio_bit_set(GPIOB, GPIO_PIN_5)
#define RELAY_CONTROL_OFF				gpio_bit_reset(GPIOB, GPIO_PIN_5)
#define RELAY_CONTROL_TOGGLE		gpio_bit_write(GPIOB, GPIO_PIN_5,(1-gpio_output_bit_get(GPIOB, GPIO_PIN_5)))



extern uint8_t COIN_CHANNEL[6];

void Master_IO_Init();
void coin_channel(uint8_t *dataBuffer);
void RESET_SLAVE_MCU();

#endif /*__MCI2_MASTER_IO_H__ */
