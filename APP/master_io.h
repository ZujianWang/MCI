#ifndef __MCI2_MASTER_IO_H__
#define __MCI2_MASTER_IO_H__

#include "gd32f30x.h"
#include "stdio.h"
#include "string.h"
#include "timer.h"
#include "wk2124.h"
#include "variables.h"
#include "libarary.h"

//LED2
#define RUN_LED_PORT				GPIOC
#define RUN_LED_PIN					GPIO_PIN_2
#define RUN_LED_ON 					gpio_bit_reset(RUN_LED_PORT, RUN_LED_PIN)
#define RUN_LED_OFF					gpio_bit_set(RUN_LED_PORT, RUN_LED_PIN)
#define RUN_LED_TOGGLE			gpio_bit_write(RUN_LED_PORT, RUN_LED_PIN,(1-gpio_output_bit_get(RUN_LED_PORT, RUN_LED_PIN)))

//LED1
#define TELEVEND_LED_PORT				GPIOC
#define TELEVEND_LED_PIN				GPIO_PIN_1
#define TELEVEND_LED_ON 				gpio_bit_reset(TELEVEND_LED_PORT, TELEVEND_LED_PIN)
#define TELEVEND_LED_OFF				gpio_bit_set(TELEVEND_LED_PORT, TELEVEND_LED_PIN)
#define TELEVEND_LED_TOGGLE			gpio_bit_write(TELEVEND_LED_PORT, TELEVEND_LED_PIN,(1-gpio_output_bit_get(TELEVEND_LED_PORT, TELEVEND_LED_PIN)))

//LED0
#define ADBLUE_LED_PORT				GPIOC
#define ADBLUE_LED_PIN				GPIO_PIN_3
#define ADBLUE_LED_ON 				gpio_bit_reset(ADBLUE_LED_PORT, ADBLUE_LED_PIN)
#define ADBLUE_LED_OFF				gpio_bit_set(ADBLUE_LED_PORT, ADBLUE_LED_PIN)
#define ADBLUE_LED_TOGGLE			gpio_bit_write(ADBLUE_LED_PORT, ADBLUE_LED_PIN,(1-gpio_output_bit_get(ADBLUE_LED_PORT, ADBLUE_LED_PIN)))

//LED3
#define BATT_LED_PORT				GPIOD
#define BATT_LED_PIN				GPIO_PIN_4
#define BATT_LED_ON 				gpio_bit_reset(BATT_LED_PORT, BATT_LED_PIN)
#define BATT_LED_OFF				gpio_bit_set(BATT_LED_PORT, BATT_LED_PIN)
#define BATT_LED_TOGGLE			gpio_bit_write(BATT_LED_PORT, BATT_LED_PIN,(1-gpio_output_bit_get(BATT_LED_PORT, BATT_LED_PIN)))

//LED4
#define B_LED_PORT				GPIOD
#define B_LED_PIN					GPIO_PIN_5
#define B_LED_ON 					gpio_bit_reset(B_LED_PORT, B_LED_PIN)
#define B_LED_OFF					gpio_bit_set(B_LED_PORT, B_LED_PIN)
#define B_LED_TOGGLE			gpio_bit_write(B_LED_PORT, B_LED_PIN,(1-gpio_output_bit_get(B_LED_PORT, B_LED_PIN)))
//LED5
#define C_LED_PORT				GPIOD
#define C_LED_PIN					GPIO_PIN_6
#define C_LED_ON 					gpio_bit_reset(C_LED_PORT, C_LED_PIN)
#define C_LED_OFF					gpio_bit_set(C_LED_PORT, C_LED_PIN)
#define C_LED_TOGGLE			gpio_bit_write(C_LED_PORT, C_LED_PIN,(1-gpio_output_bit_get(C_LED_PORT, C_LED_PIN)))

//RELAY
#define RELAY_CONTROL_PORT		GPIOB
#define RELAY_CONTROL_PIN			GPIO_PIN_5
#define RELAY_CONTROL_ON 			gpio_bit_reset(RELAY_CONTROL_PORT, RELAY_CONTROL_PIN)
#define RELAY_CONTROL_OFF			gpio_bit_set(RELAY_CONTROL_PORT, RELAY_CONTROL_PIN)
#define RELAY_CONTROL_TOGGLE	gpio_bit_write(RELAY_CONTROL_PORT, RELAY_CONTROL_PIN,(1-gpio_output_bit_get(RELAY_CONTROL_PORT, RELAY_CONTROL_PIN)))



extern uint8_t COIN_CHANNEL[6];

void Master_IO_Init(void);
void coin_channel(uint8_t *dataBuffer);
void Detect_BATT(void);

#endif /*__MCI2_MASTER_IO_H__ */
