#ifndef __MCI2_COIN_H__
#define __MCI2_COIN_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdint.h>
#include "variables.h"
#include "libarary.h"
#include "wk2124.h"
#include "Internal_flash.h"

#define COIN_USART 					UART4
#define COIN_USART_RCC 			RCU_UART4
#define	COIN_USART_TX_GPIO	GPIOC
#define	COIN_USART_RX_GPIO	GPIOD
#define	COIN_USART_TX_PIN		GPIO_PIN_12
#define	COIN_USART_RX_PIN		GPIO_PIN_2

#define UNKNOW_COIN_RETURN			0
#define COMMAND_COIN_RETURN			1
#define QUERY_COIN_RETURN				2

#define COIN_MIN_FRAME_LEN					5

#define COIN_FRAME_HEADER1					0x01
#define COIN_FRAME_HEADER2					0x0B
#define COIN_FRAME_HEADER2_COMMAND	0x00
#define COIN_FRAME_HEADER3					0x02
#define COIN_FRAME_HEADER4					0x00
#define COIN_FRAME_HEADER5_COMMAND 	0xFD

#define UNKNOWN_COIN			0x00
#define TK001A						0x01
#define GB010A            0x02
#define GB020A            0x03
#define GB050A            0x04
#define GB100A            0x05
#define GB200A            0x06
#define GB010B            0x07
#define CARD							0x08

#define TK002A						0x09
#define EU010A            0x0A
#define EU020A            0x0B
#define EU050A            0x0C
#define EU100A            0x0D
#define EU200A            0x0E
#define GB010C            0x0F
#define GB100B            0x10


static const uint8_t ucEnableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0xff,0xff,0x16};//mci使能投币机
static const uint8_t ucDisableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0x00,0x00,0x14};//mci失能投币机
static const uint8_t ucPollingCredit[5] = {0x02,0x00,0x01,0xE5,0x18};//mci查询
static const uint8_t ucDefaultCoinBytes[16]={0x01,0x0B,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xF2};//投币机查询回复
static const uint8_t ucDefaultCoinChannelReply[5] = {0x01,0x00,0x02,0x00,0xFD};//投币机使能/失能回复


void coin_uartx_init(void);
void coin_uart_send_data(const uint8_t *data,uint16_t datalen);

void ProccessCoinUARTInBuffer(void);
void ProccessCoinCommand(void);

#endif /*__MCI2_COIN_H__ */
