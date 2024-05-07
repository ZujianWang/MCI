#ifndef __SPI_COMMUNICATION_H__
#define __SPI_COMMUNICATION_H__

#include <stdio.h>
#include "gd32f30x.h"
#include "platform.h"
#include "libarary.h"
#include "variables.h"

#define MASTER_COM_SPI                    SPI1
#define SLAVE_COM_SPI                     SPI0

#define MSPI2_SSPI1_M_GPIO_RCC            RCU_GPIOB
#define MSPI2_SSPI1_M_GPIO_PORT           GPIOB
#define MSPI2_SSPI1_M_MOSI_PIN            GPIO_PIN_15
#define MSPI2_SSPI1_M_MISO_PIN            GPIO_PIN_14
#define MSPI2_SSPI1_M_SCK_PIN             GPIO_PIN_13
#define MSPI2_SSPI1_M_NSS_PIN             GPIO_PIN_12

#define MSPI2_SSPI1_S_GPIO_RCC            RCU_GPIOA
#define MSPI2_SSPI1_S_GPIO_PORT           GPIOA
#define MSPI2_SSPI1_S_MOSI_PIN            GPIO_PIN_7
#define MSPI2_SSPI1_S_MISO_PIN            GPIO_PIN_6
#define MSPI2_SSPI1_S_SCK_PIN             GPIO_PIN_5
#define MSPI2_SSPI1_S_NSS_PIN             GPIO_PIN_4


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

void SPICommunicationInit();
void debug_uartx_init(void);
int fputc(int ch, FILE *f);
void spi_send_data(const uint8_t *data,uint16_t datalen);


#endif /*__SPI_COMMUNICATION_H__ */

