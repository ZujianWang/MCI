#ifndef __MCI2_WK2124_H__
#define __MCI2_WK2124_H__

#include "gd32f30x.h"
#include "stdio.h"
#include "string.h"
#include "variables.h"
#include "libarary.h"
#include "timer.h"

#define WK2124_PORT				GPIOE
#define WK2124_RST_PIN		GPIO_PIN_12
#define WK2124_IRQ_PIN		GPIO_PIN_11

/****************************************************/
/*External clock=11.0592Mhz*/
#define 	WK2XXX_FREQ_CLK     (11059200)
/*TX FIFO Trigger level*/
#define 	WK2XXX_TX_FIFO_ TRI    (0X10)
/*RX FIFO Trigger level*/
#define 	WK2XXX_RX_FIFO_ TRI    (0X40)

/* WK2xxx Global register 6-bit address definitions */
#define 	WK2XXX_GENA     0X00
#define 	WK2XXX_GRST     0X01
#define 	WK2XXX_GIER     0X10
#define 	WK2XXX_GIFR     0X11

/*WK2xxx  slave rigister 4-bit address definitions*/
#define 	WK2XXX_SPAGE    0X03
//PAGE0
#define 	WK2XXX_SCR      0X04
#define 	WK2XXX_LCR      0X05
#define 	WK2XXX_FCR      0X06
#define 	WK2XXX_SIER     0X07
#define 	WK2XXX_SIFR     0X08
#define 	WK2XXX_TFCNT    0X09
#define 	WK2XXX_RFCNT    0X0A
#define 	WK2XXX_FSR      0X0B
#define 	WK2XXX_LSR      0X0C
#define 	WK2XXX_FDAT     0X0D
//PAGE1
#define 	WK2XXX_BAUD1    0X04
#define 	WK2XXX_BAUD0    0X05
#define 	WK2XXX_PRES     0X06
#define 	WK2XXX_RFTL     0X07
#define 	WK2XXX_TFTL     0X08

/********************************************************/
/* GENA register bits */
#define 	WK2XXX_UT4EN	0x08
#define 	WK2XXX_UT3EN	0x04
#define 	WK2XXX_UT2EN	0x02
#define 	WK2XXX_UT1EN	0x01
//GRST
#define 	WK2XXX_UT4SLEEP	0x80
#define 	WK2XXX_UT3SLEEP	0x40
#define 	WK2XXX_UT2SLEEP	0x20
#define 	WK2XXX_UT1SLEEP	0x10
#define 	WK2XXX_UT4RST	0x08
#define 	WK2XXX_UT3RST	0x04
#define 	WK2XXX_UT2RST	0x02
#define 	WK2XXX_UT1RST	0x01
//GIER
#define 	WK2XXX_UT4IE	0x08
#define 	WK2XXX_UT3IE	0x04
#define 	WK2XXX_UT2IE	0x02
#define 	WK2XXX_UT1IE	0x01
//GIFR
#define 	WK2XXX_UT4INT	0x08
#define 	WK2XXX_UT3INT	0x04
#define 	WK2XXX_UT2INT	0x02
#define 	WK2XXX_UT1INT	0x01
/* GPDIR register bits */
/* GPDAT register bits */
//SPAGE
#define 	WK2XXX_SPAGE0	  0x00
#define 	WK2XXX_SPAGE1   0x01
//SCR
#define 	WK2XXX_SLEEPEN	0x04
#define 	WK2XXX_TXEN     0x02
#define 	WK2XXX_RXEN     0x01
//LCR
#define 	WK2XXX_BREAK	  0x20
#define 	WK2XXX_IREN     0x10
#define 	WK2XXX_PAEN     0x08
#define 	WK2XXX_PAM1     0x04
#define 	WK2XXX_PAM0     0x02
#define 	WK2XXX_STPL     0x01
/* FCR register bits */
//#define 	FCR_TFTRIG1_BIT	      (1 << 7)
//#define 	FCR_TFTRIG0_BIT       (1 << 6)
//#define 	FCR_RFTRIG1_BIT	      (1 << 5)
//#define 	FCR_RFTRIG0_BIT       (1 << 4)
//#define 	FCR_TFEN_BIT          (1 << 3)
//#define 	FCR_RFEN_BIT          (1 << 2)
//#define 	FCR_TFRST_BIT         (1 << 1)
//#define 	FCR_RFRST_BIT         (1 << 0)
//SIER
#define 	WK2XXX_FERR_IEN      0x80
#define 	WK2XXX_CTS_IEN       0x40
#define 	WK2XXX_RTS_IEN       0x20
#define 	WK2XXX_XOFF_IEN      0x10
#define 	WK2XXX_TFEMPTY_IEN   0x08
#define 	WK2XXX_TFTRIG_IEN    0x04
#define 	WK2XXX_RXOUT_IEN     0x02
#define 	WK2XXX_RFTRIG_IEN    0x01
//SIFR
#define 	WK2XXX_FERR_INT      0x80
#define 	WK2XXX_CTS_INT       0x40
#define 	WK2XXX_RTS_INT       0x20
#define 	WK2XXX_XOFF_INT      0x10
#define 	WK2XXX_TFEMPTY_INT   0x08
#define 	WK2XXX_TFTRIG_INT    0x04
#define 	WK2XXX_RXOVT_INT     0x02
#define 	WK2XXX_RFTRIG_INT    0x01

//FSR
#define 	WK2XXX_RFOE     0x80
#define 	WK2XXX_RFBI     0x40
#define 	WK2XXX_RFFE     0x20
#define 	WK2XXX_RFPE     0x10
#define 	WK2XXX_RDAT     0x08
#define 	WK2XXX_TDAT     0x04
#define 	WK2XXX_TFULL    0x02
#define 	WK2XXX_TBUSY    0x01
//LSR
#define 	WK2XXX_OE       0x08
#define 	WK2XXX_BI       0x04
#define 	WK2XXX_FE       0x02
#define 	WK2XXX_PE       0x01

#define WK2XXX_UART_STOPBITS_1                     0x00  //停止位1位
#define WK2XXX_UART_STOPBITS_2                     ((uint8_t)LCR_STPL_BIT)//停止位2位

/**UART_Parity : UART Parity  */
#define WK2XXX_UART_PARITY_NONE                    0x00
#define WK2XXX_UART_PARITY_SPACE                   ((uint8_t)( LCR_PAEN_BIT)) //有校验
#define WK2XXX_UART_PARITY_EVEN                    ((uint8_t)(LCR_PAM1_BIT | LCR_PAEN_BIT))//偶校验
#define WK2XXX_UART_PARITY_ODD                     ((uint8_t)(LCR_PAM0_BIT | LCR_PAEN_BIT)) //奇校验
#define WK2XXX_UART_PARITY_MARK                    ((uint8_t)(LCR_PAM0_BIT | LCR_PAM1_BIT|LCR_PAEN_BIT)) //1校验


#define DAM_PORT 				1
#define SWIPE_CARD_PORT 2
#define DEBUG_PORT 			3
#define RESERV_PORT 		4

void Wk2124_SpiInit(void);
uint8_t SPI_ReadWriteByte(uint8_t TxData);

void SPI_CS_L(void);
void SPI_CS_H(void);
void WkWriteGReg(unsigned char greg,unsigned char dat);
uint8_t WkReadGReg(unsigned char greg);
void WkWriteSReg(uint8_t port,uint8_t sreg,uint8_t dat);
uint8_t WkReadSReg(uint8_t port,uint8_t sreg);
void WkWriteSFifo(uint8_t port,uint8_t *dat,int num);
void WkReadSFifo(uint8_t port,uint8_t *rec,int num);
int Wk2xxxTxChars(uint8_t port,int len,uint8_t *sendbuf);
int Wk2xxxRxChars(uint8_t port,uint8_t *recbuf);

int fputc(int ch, FILE *f);
void StartBar(const uint8_t *ch);
void EndBar();

void Wk2xxxDeInit(uint8_t port);
void WkUartInit(uint8_t port);
uint8_t WkUartSetBaud(uint8_t port,uint32_t baudrate);
void Wk2124Init(void);
uint8_t WkUartProcess(void);

#endif
