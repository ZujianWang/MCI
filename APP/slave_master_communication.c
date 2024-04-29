#include "slave_master_communication.h"

void SlaveSPICommunicationInit()
{
	spi_parameter_struct spi_init_struct;
	
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_SPI0);
	rcu_periph_clock_enable(RCU_AF);

	gpio_init(SSPI0_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, SSPI0_MOSI_PIN | SSPI0_SCK_PIN);
	gpio_init(SSPI0_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, SSPI0_MISO_PIN);
	gpio_init(SSPI0_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, SSPI0_NSS_PIN);

	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_SLAVE;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_HIGH_PH_2EDGE;
	spi_init_struct.nss                  = SPI_NSS_HARD;
	spi_init_struct.prescale             = SPI_PSC_64;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(SPI1, &spi_init_struct);

	spi_ti_mode_enable(SPI0);
	spi_enable(SPI0);
	nvic_irq_enable(SPI0_IRQn,2,2);
}

void SPI0_IRQHandler(void)
{
	uint8_t temp;
	if(spi_i2s_flag_get(SPI0,SPI_FLAG_RBNE) == SET)
	{
		temp = spi_i2s_data_receive(SPI0);
		AddDataToQueue(temp,(typQueuePoint *)&SlaveInBufferPoint,(uint8_t *)&SlaveInBuffer);
		
		if(SlaveInBufferPoint.QueueLen > 3)
		{
			ucPrintDebugFlag = 1;
		}
	}
}


