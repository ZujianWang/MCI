#ifndef __MCI2_COIN_UART_H__
#define __MCI2_COIN_UART_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include "libarary.h"

#define COIN_USART 					UART4
#define COIN_USART_RCC 			RCU_UART4
#define	COIN_USART_TX_RCC		RCU_GPIOC//PC12:TX
#define	COIN_USART_RX_RCC		RCU_GPIOD//PD2:RX
#define	COIN_USART_TX_GPIO	GPIOC
#define	COIN_USART_RX_GPIO	GPIOD
#define	COIN_USART_TX_PIN		GPIO_PIN_12
#define	COIN_USART_RX_PIN		GPIO_PIN_2

#define	COIN_POWER_RCC			RCU_GPIOB//power:PB5
#define COIN_POWER_GPIO			GPIOB
#define COIN_POWER_PIN			GPIO_PIN_5

void coin_uartx_init(void);
void coin_uart_send_byte(uint8_t data);
void coin_uart_send_data(uint8_t *data,uint16_t datalen);
void myUART_data_transmit(uint32_t uart_port, char *cmd);
#endif
