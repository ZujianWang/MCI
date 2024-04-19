#ifndef __MCI2_PAYTEF_H__
#define __MCI2_PAYTEF_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdint.h>
#include "variables.h"
#include "debug_usart.h"
#include "timer1.h"
#include "libarary.h"
#include "master_io.h"

#define PAYTEF_USART 					USART1
#define PAYTEF_USART_RCC 			RCU_USART1
#define	PAYTEF_USART_RX_RCC		RCU_GPIOA//PA2:TX
#define	PAYTEF_USART_TX_RCC		RCU_GPIOA//PA3:RX
#define	PAYTEF_USART_RX_GPIO	GPIOA
#define	PAYTEF_USART_TX_GPIO	GPIOA
#define	PAYTEF_USART_RX_PIN		GPIO_PIN_3
#define	PAYTEF_USART_TX_PIN		GPIO_PIN_2

//#define TELEVEND_MIN_ACK_LENGTH		8
#define TELEVEND_COMMAND_INDEX		4
#define TELEVEND_DATA_INDEX				6

#define Version_1_Value         0x00
#define Version_2_Value         0x00
#define Version_3_Value         0x01

#define TELEVEND_HEADER								0xFA

extern const uint16_t ui16DefaultNayaxOverTimeCount[];

void paytef_uartx_init(void);
void paytef_uart_send_data(const uint8_t *data,uint16_t datalen);

void SendPaytefCommand();
void ResetNayaxUnit();
void ProccessPaytefUARTInBuffer();

#endif /*__MCI2_COIN_H__ */
