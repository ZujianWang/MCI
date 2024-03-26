#ifndef __MCI2_DEBUG_UART_H__
#define __MCI2_DEBUG_UART_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdio.h>
//uart3  RX:PC11 TX:PC10
#define DEBUG_USART 					UART3
#define DEBUG_USART_RCC 			RCU_UART3
#define	DEBUG_USART_TX_RCC		RCU_GPIOC
#define	DEBUG_USART_RX_RCC		RCU_GPIOC
#define	DEBUG_USART_TX_GPIO		GPIOC
#define	DEBUG_USART_RX_GPIO		GPIOC
#define	DEBUG_USART_TX_PIN		GPIO_PIN_10
#define	DEBUG_USART_RX_PIN		GPIO_PIN_11

void debug_uartx_init(void);
int fputc(int ch, FILE *f);
#endif
