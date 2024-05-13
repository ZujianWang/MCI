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


#define PARAMETER_FRAME_MIN_LENGTH		6

#define MAIN_FRAME_HEADER		0xFA
#define CARD_FRAME_HEADER		0xF5


#define SET_PARAMETER						0x00
#define QUERY_CARD_RECORD				0x01
#define SET_ACCOUNT							0x02
#define GET_PARAMETER						0x03
#define GET_ACCOUNT							0x04
//#define SET_BLACK_ACCOUNT			0x05
//#define GET_BLACK_ACCOUNT			0x06
#define SET_RUN_SETTINGS				0x07
#define GET_RUN_SETTINGS				0x08
#define SET_ADBLUE_SETTINGS			0x09
#define GET_ADBLUE_SETTINGS			0x0A
#define GET_TRANSACTION_DATA		0x0C
#define SET_NAYAX_SETTINGS			0x0D
#define GET_NAYAX_SETTINGS			0x0E



extern uint32_t mProductId;

void SPICommunicationInit();
uint8_t spi_receive_send_byte(uint8_t data);
void spi_receive_send_data(uint8_t *sendData,uint16_t datalen);

void debug_uartx_init(void);
int fputc(int ch, FILE *f);

void ProccessParameterUARTInBuffer();


#endif /*__SPI_COMMUNICATION_H__ */

