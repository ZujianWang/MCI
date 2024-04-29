#ifndef __MCI2_DEBUG_UART_H__
#define __MCI2_DEBUG_UART_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdio.h>
#include "platform.h"

//uart3  RX:PC11 TX:PC10
#define DEBUG_USART 					UART3
#define DEBUG_USART_RCC 			RCU_UART3
#define	DEBUG_USART_TX_RCC		RCU_GPIOC
#define	DEBUG_USART_RX_RCC		RCU_GPIOC
#define	DEBUG_USART_TX_GPIO		GPIOC
#define	DEBUG_USART_RX_GPIO		GPIOC
#define	DEBUG_USART_TX_PIN		GPIO_PIN_10
#define	DEBUG_USART_RX_PIN		GPIO_PIN_11

#define SLAVE_USART0_GPIO_RCC                       RCU_GPIOA
#define SLAVE_USART0_RCC                            RCU_USART0
#define SLAVE_USART0_GPIO_PORT                      GPIOA
#define SLAVE_USART0_GPIO_TX                        GPIO_PIN_9
#define SLAVE_USART0_GPIO_RX                        GPIO_PIN_10


extern uint32_t mProductId;

void debug_uartx_init(void);
int fputc(int ch, FILE *f);
#endif
