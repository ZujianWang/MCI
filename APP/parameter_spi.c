#include "parameter_spi.h"

void SPICommunicationInit()
{
	spi_parameter_struct spi_init_struct;

	rcu_periph_clock_enable(MSPI2_SSPI1_M_GPIO_RCC);
	rcu_periph_clock_enable(RCU_SPI1);
	rcu_periph_clock_enable(RCU_AF);

	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_SCK_PIN);
	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_MOSI_PIN);		
	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_MISO_PIN);
	gpio_init(MSPI2_SSPI1_M_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI2_SSPI1_M_NSS_PIN);

	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_MASTER;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_HIGH_PH_2EDGE;
	spi_init_struct.nss                  = SPI_NSS_HARD;
	spi_init_struct.prescale             = SPI_PSC_256;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(MASTER_COM_SPI, &spi_init_struct);

	spi_ti_mode_enable(MASTER_COM_SPI);
	spi_enable(MASTER_COM_SPI);	
	
//	nvic_irq_enable(SPI1_IRQn,3,0);
}

//uint8_t spi_receive_send_byte(uint8_t data)
//{
//	spi_i2s_data_transmit(SPI1, data);
//	while(spi_i2s_flag_get(SPI1, SPI_FLAG_TBE) == RESET);
//	while(spi_i2s_flag_get(SPI1, SPI_FLAG_TRANS) == SET);
//	return spi_i2s_data_receive(SPI1);
//}

//void spi_receive_send_data(uint8_t *sendData,uint16_t datalen)
//{
//	uint8_t temp;
//	uint32_t i = 0;
//	
//	for(i=0;i<datalen;i++)
//	{
//		ParameterInBuffer[i] = spi_receive_send_byte(*sendData++);
//	}
//}

int fputc(int ch, FILE *f)
{
	if(runConfig.ucIsDebugMode)
	{
//		spi_i2s_data_transmit(SPI1, (uint8_t)ch);
//		while(spi_i2s_flag_get(SPI1, SPI_FLAG_TBE) == RESET);
		usart_data_transmit(DEBUG_USART, (uint8_t)ch);
		while(RESET == usart_flag_get(DEBUG_USART, USART_FLAG_TBE));
		return ch;
	}
}

void debug_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	
	rcu_periph_clock_enable(DEBUG_USART_RCC);
	rcu_periph_clock_enable(DEBUG_USART_RX_RCC);
	//PA2:TX  PA3:RX
	gpio_init(DEBUG_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, DEBUG_USART_TX_PIN);
	gpio_init(DEBUG_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ,DEBUG_USART_RX_PIN);
	//配置DEBUG_USART的工作参数
	usart_deinit(DEBUG_USART);
	usart_baudrate_set(DEBUG_USART, 115200U);        //波特率
	usart_parity_config(DEBUG_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(DEBUG_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(DEBUG_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(DEBUG_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(DEBUG_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(DEBUG_USART);
}



