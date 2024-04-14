#ifndef __MCI2_4G_MODULE_UART_H__
#define __MCI2_4G_MODULE_UART_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include "libarary.h"


#define MODULE_4G_USART 					UART4
#define MODULE_4G_USART_RCC 			RCU_UART4
#define	MODULE_4G_USART_TX_GPIO		GPIOC
#define	MODULE_4G_USART_RX_GPIO		GPIOD
#define	MODULE_4G_USART_TX_PIN		GPIO_PIN_12
#define	MODULE_4G_USART_RX_PIN		GPIO_PIN_2


void coin_uartx_init(void);
void coin_uart_send_data(const uint8_t *data,uint16_t datalen);
#endif
