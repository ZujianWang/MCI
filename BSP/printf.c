#include "printf.h"

int fputc(int ch, FILE *f)
{
    usart_data_transmit(USART0, (uint8_t)ch);
    while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
    return ch;
}

void DebugUARTInit(uint32_t baud_rate){

	rcu_periph_clock_enable(SLAVE_USART0_GPIO_RCC);
	rcu_periph_clock_enable(SLAVE_USART0_RCC);

	gpio_init(SLAVE_USART0_GPIO_PORT, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, SLAVE_USART0_GPIO_TX);
	gpio_init(SLAVE_USART0_GPIO_PORT, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, SLAVE_USART0_GPIO_RX);
	
	usart_deinit(USART0);
	usart_baudrate_set(USART0, baud_rate);
	usart_word_length_set(USART0, USART_WL_8BIT);
	usart_stop_bit_set(USART0, USART_STB_1BIT);
	usart_parity_config(USART0, USART_PM_NONE);
	usart_receive_config(USART0, USART_RECEIVE_ENABLE);
	usart_transmit_config(USART0, USART_TRANSMIT_ENABLE);
	usart_enable(USART0);

    usart_interrupt_enable(USART0, USART_INT_RBNE);
    nvic_irq_enable(USART0_IRQn, 2, 2);

	return;
}
