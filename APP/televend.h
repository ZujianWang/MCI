#ifndef __MCI2_TELEVEND_H__
#define __MCI2_TELEVEND_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdint.h>
#include "wk2124.h"
#include "master_rtc.h"
#include "libarary.h"
#include "variables.h"

#define TELEVEND_USART 					USART1
#define TELEVEND_USART_RCC 			RCU_USART1
#define	TELEVEND_USART_RX_RCC		RCU_GPIOA//PA2:TX
#define	TELEVEND_USART_TX_RCC		RCU_GPIOA//PA3:RX
#define	TELEVEND_USART_RX_GPIO	GPIOA
#define	TELEVEND_USART_TX_GPIO	GPIOA
#define	TELEVEND_USART_RX_PIN		GPIO_PIN_3
#define	TELEVEND_USART_TX_PIN		GPIO_PIN_2

void televend_uartx_init(void);
void televend_uart_send_data(const uint8_t *data,uint16_t datalen);
void GenerateMultiPulseArray(uint16_t adBlueValue);
void ProcessCardTransaction(uint16_t price);

#endif /*__MCI2_TELEVEND_H__ */
