#ifndef __MCI2_PAYTEF_UART_H__
#define __MCI2_PAYTEF_UART_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include "libarary.h"
#include "variables.h"
#include "debug_usart.h"

#define PAYTEF_USART 					USART1
#define PAYTEF_USART_RCC 			RCU_USART1
#define	PAYTEF_USART_RX_RCC		RCU_GPIOA//PA2:TX
#define	PAYTEF_USART_TX_RCC		RCU_GPIOA//PA3:RX
#define	PAYTEF_USART_RX_GPIO	GPIOA
#define	PAYTEF_USART_TX_GPIO	GPIOA
#define	PAYTEF_USART_RX_PIN		GPIO_PIN_3
#define	PAYTEF_USART_TX_PIN		GPIO_PIN_2

void paytef_uartx_init(void);
void paytef_uart_send_data(const uint8_t *data,uint16_t datalen);




#endif
