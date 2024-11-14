#ifndef __MCI2_TOUCHSCREEN_H__
#define __MCI2_TOUCHSCREEN_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include <stdint.h>
#include <string.h>
#include "nayax.h"
#include "wk2124.h"
#include "Internal_flash.h"
#include "variables.h"
#include "libarary.h"

#define TOUCHSCREEN_USART 					USART2
#define TOUCHSCREEN_USART_RCC 			RCU_USART2
#define	TOUCHSCREEN_USART_TX_GPIO		GPIOB
#define	TOUCHSCREEN_USART_RX_GPIO		GPIOB
#define	TOUCHSCREEN_USART_TX_PIN		GPIO_PIN_10
#define	TOUCHSCREEN_USART_RX_PIN		GPIO_PIN_11

//power:PD3  高电平：亮  
#define TOUCHSCREEN_POWER_GPIO			GPIOD
#define TOUCHSCREEN_POWER_PIN				GPIO_PIN_3



#define TOUCHSCREEN_MIN_FRAME_LEN					6

#define TOUCHSCREEN_HEADER1					0xA5
#define TOUCHSCREEN_HEADER2					0x5A

#define TOUCHSCREEN_WRITE					0x82
#define TOUCHSCREEN_READ					0x83

#define TOUCHSCREEN_RUNCFG_ADDR		0xF0
#define TOUCHSCREEN_4GCFG_ADDR		0xF1
#define TOUCHSCREEN_LAYOUT_ADDR		0xA0
#define TOUCHSCREEN_Factory_Reset_ADDR1		0x20		//factory reset
#define TOUCHSCREEN_Factory_Reset_ADDR2		0xB0
#define TOUCHSCREEN_Factory_Reset_VALUE		0xFC

#define TOUCHSCREEN_PWFLG_ADDR		0xF2
#define TOUCHSCREEN_PWERRFLG_ADDR 0xF3

#define TOUCHSCREEN_RUNCFG1				0x01
#define TOUCHSCREEN_RUNCFG2				0x00
#define TOUCHSCREEN_4GCFG1				0x02
#define TOUCHSCREEN_4GCFG2				0x00
#define TOUCHSCREEN_LAYOUT1				0x21
#define TOUCHSCREEN_LAYOUT2				0x22
#define TOUCHSCREEN_LAYOUT3				0x23
#define TOUCHSCREEN_LAYOUT4				0x24
#define TOUCHSCREEN_LAYOUT5				0x25
#define TOUCHSCREEN_LAYOUT6				0x26

#define TOUCHSCREEN_MAIN_SCREEN 		0x00
#define TOUCHSCREEN_PASSWORD_SCREEN 0x07



void touchscreen_uartx_init(void);
void touchscreen_uart_send_data(const uint8_t *data,uint16_t datalen);

void SendTouchScreenData(void);
void ProcessTouchScreenUARTInBuffer(void);

#endif /*__MCI2_TOUCHSCREEN_H__ */
