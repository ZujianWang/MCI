#ifndef __SPI_COMMUNICATION_H__
#define __SPI_COMMUNICATION_H__

#include <stdio.h>
#include "gd32f30x.h"
#include "master_io.h"
#include "timer.h"
#include "libarary.h"
#include "variables.h"

#define MASTER_COM_SPI                    SPI1

#define MSPI2_SSPI1_M_GPIO_RCC            RCU_GPIOB
#define MSPI2_SSPI1_M_GPIO_PORT           GPIOB
#define MSPI2_SSPI1_M_MOSI_PIN            GPIO_PIN_15
#define MSPI2_SSPI1_M_MISO_PIN            GPIO_PIN_14
#define MSPI2_SSPI1_M_SCK_PIN             GPIO_PIN_13
#define MSPI2_SSPI1_M_NSS_PIN             GPIO_PIN_12

#define DEBUG_USART 					UART3
#define DEBUG_USART_RCC 			RCU_UART3
#define	DEBUG_USART_TX_RCC		RCU_GPIOC
#define	DEBUG_USART_RX_RCC		RCU_GPIOC
#define	DEBUG_USART_TX_GPIO		GPIOC
#define	DEBUG_USART_RX_GPIO		GPIOC
#define	DEBUG_USART_TX_PIN		GPIO_PIN_10
#define	DEBUG_USART_RX_PIN		GPIO_PIN_11


void SPICommunicationInit();
uint8_t spi_receive_send_byte(uint8_t data);
void spi_receive_send_data(uint8_t *sendData,uint16_t datalen);

void debug_uartx_init(void);
int fputc(int ch, FILE *f);

#endif /*__SPI_COMMUNICATION_H__ */

