#include "master_slave_communication.h"

void MasterSPICommunicationInit()
{
	spi_parameter_struct spi_init_struct;
	
	rcu_periph_clock_enable(RCU_SPI1);

	gpio_init(MSPI1_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI1_MOSI_PIN | MSPI1_SCK_PIN);
	gpio_init(MSPI1_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, MSPI1_MISO_PIN);
	gpio_init(MSPI1_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MSPI1_NSS_PIN);

	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_MASTER;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_HIGH_PH_2EDGE;
	spi_init_struct.nss                  = SPI_NSS_HARD;
	spi_init_struct.prescale             = SPI_PSC_64;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(SPI1, &spi_init_struct);

	spi_ti_mode_enable(SPI1);
	spi_enable(SPI1);
	nvic_irq_enable(SPI1_IRQn,2,2);
}



