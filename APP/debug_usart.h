#ifndef __MCI2_DEBUG_UART_H__
#define __MCI2_DEBUG_UART_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdio.h>

#define DEBUG_USART 					USART1
#define DEBUG_USART_RCC 			RCU_USART1
#define	DEBUG_USART_TX_RCC		RCU_GPIOA//PA2:TX
#define	DEBUG_USART_RX_RCC		RCU_GPIOA//PA3:RX
#define	DEBUG_USART_TX_GPIO		GPIOA
#define	DEBUG_USART_RX_GPIO		GPIOA
#define	DEBUG_USART_TX_PIN		GPIO_PIN_2
#define	DEBUG_USART_RX_PIN		GPIO_PIN_3

void debug_uartx_init(void);
int fputc(int ch, FILE *f);
#endif
