#include "debug_usart.h"

/**
*@brief:debug串口初始化 
*@param  波特率：9600
*@retval NONE
*/
//void debug_uartx_init(void)
//{
//	/* 初始化时钟和对应的io口 */	
//	rcu_periph_clock_enable(DEBUG_USART_RCC);
//	rcu_periph_clock_enable(DEBUG_USART_RX_RCC);
//	//PA2:TX  PA3:RX
//	gpio_init(DEBUG_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, DEBUG_USART_TX_PIN);
//	gpio_init(DEBUG_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ,DEBUG_USART_RX_PIN);
//	//配置DEBUG_USART的工作参数
//	usart_deinit(DEBUG_USART);
//	usart_baudrate_set(DEBUG_USART, 115200U);        //波特率
//	usart_parity_config(DEBUG_USART, USART_PM_NONE); //无奇偶校验
//	usart_word_length_set(DEBUG_USART, USART_WL_8BIT); //bit长度
//	usart_stop_bit_set(DEBUG_USART, USART_STB_1BIT);   //停止位
//	usart_transmit_config(DEBUG_USART, USART_TRANSMIT_ENABLE); //使能发送
//	usart_receive_config(DEBUG_USART, USART_RECEIVE_ENABLE);   //使能接收	
//	usart_enable(DEBUG_USART);
//	
////	usart_interrupt_enable(DEBUG_USART, USART_INT_RBNE);
////  nvic_irq_enable(USART1_IRQn,2,3);
//}

//int fputc(int ch, FILE *f)
//{
//	usart_data_transmit(DEBUG_USART, (uint8_t)ch);
//  while(RESET == usart_flag_get(DEBUG_USART, USART_FLAG_TBE));
//	return ch;
//}

void debug_uartx_init()
{
    // Enable related clocks
    rcu_periph_clock_enable(SLAVE_USART0_GPIO_RCC);
    rcu_periph_clock_enable(SLAVE_USART0_RCC);

    // Configure GPIO pins
    gpio_init(SLAVE_USART0_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, SLAVE_USART0_GPIO_TX);
    gpio_init(SLAVE_USART0_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, SLAVE_USART0_GPIO_RX);

    // Initialize USART
    usart_deinit(USART0);
    usart_baudrate_set(USART0, 115200U);
    usart_word_length_set(USART0, USART_WL_8BIT);
    usart_stop_bit_set(USART0, USART_STB_1BIT);
    usart_parity_config(USART0, USART_PM_NONE);
    usart_receive_config(USART0, USART_RECEIVE_ENABLE);
    usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
    usart_enable(USART0);

    // Enable USART interrupts
    usart_interrupt_enable(USART0, USART_INT_RBNE);
    nvic_irq_enable(USART0_IRQn, 2, 0);
}

int fputc(int ch, FILE *f)
{
	switch (mProductId)
	{
		case PRODUCT_ID_MASTER:
				spi_i2s_data_transmit(SPI1, (uint8_t)ch);
				while(RESET == spi_i2s_flag_get(SPI1, SPI_FLAG_TBE));        
				break;
		case PRODUCT_ID_SLAVE:
				usart_data_transmit(USART0, (uint8_t)ch);
				while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
				break;
		default:
				break;
	}    
    return ch;
}
