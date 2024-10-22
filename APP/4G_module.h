#ifndef __MCI2_4G_MODULE_H__
#define __MCI2_4G_MODULE_H__

/**
@brief: 串口处理的模块
*/
#include <stdint.h>
#include <string.h>
#include "gd32f30x.h"
#include "timer.h"
#include "libarary.h"
#include "wk2124.h"
#include "ota.h"

#define MODULE_4G_USART 					USART0
#define MODULE_4G_USART_RCC 			RCU_USART0
#define	MODULE_4G_USART_TX_GPIO		GPIOA
#define	MODULE_4G_USART_RX_GPIO		GPIOA
#define	MODULE_4G_USART_TX_PIN		GPIO_PIN_9
#define	MODULE_4G_USART_RX_PIN		GPIO_PIN_10

#define	MODULE_4G_PWR_EN_GPIO			GPIOE
#define	MODULE_4G_PWR_EN_PIN			GPIO_PIN_15
//#define	MODULE_4G_DTR_WAKEUP_GPIO	GPIOE
//#define	MODULE_4G_DTR_WAKEUP_PIN	GPIO_PIN_10

void module_4g_uartx_init(void);
void module_4g_data_transmit(char *cmd);
void module_4g_send_data(const uint8_t *data,uint16_t datalen);

void Proccess4GModuleCommand(void);
void Proccess4GModuleUARTInBuffer(void);
#endif
