#include "paytef_usart.h"

/**
*@brief: 读卡器串口初始化
*@param  波特率：115200
*@retval NONE
*/
void paytef_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	
	rcu_periph_clock_enable(PAYTEF_USART_RCC);

	//PA2:RX  PA3:TX
	gpio_init(PAYTEF_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, PAYTEF_USART_TX_PIN);
	gpio_init(PAYTEF_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, PAYTEF_USART_RX_PIN);
	
	//配置PAYTEF_USART的工作参数
	usart_deinit(PAYTEF_USART);
	usart_baudrate_set(PAYTEF_USART, 115200U);        //波特率
	usart_parity_config(PAYTEF_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(PAYTEF_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(PAYTEF_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(PAYTEF_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(PAYTEF_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(PAYTEF_USART);
	
	usart_interrupt_enable(PAYTEF_USART, USART_INT_RBNE);
  nvic_irq_enable(USART1_IRQn,0,1);
}

/**
*@brief: PAYTEF_USART发送一个字节
*@param data：待发送字节
*@retval NONE
*/
void paytef_uart_send_byte(uint8_t data)
{
	usart_data_transmit(PAYTEF_USART, data);	
	while(usart_flag_get(PAYTEF_USART, USART_FLAG_TBE)==RESET);
}

/**
*@brief: PAYTEF_USART发送字符串
*@param data：待发送字符串指针
*@param datalen：待发送字符串长度
*@retval NONE
*/
void paytef_uart_send_data(const uint8_t *data,uint16_t datalen)
{
	uint8_t i = 0;
#ifdef DEBUG_PAYTEF
		printf("TX:%d\t",datalen);
		for(i=0;i<datalen;i++)
		{
			uint8_t dataValue=PaytefOutBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif
	for(i=0;i<datalen;i++)
	{
		paytef_uart_send_byte(*data++);
	}
}

//PAYTEF_USART接收中断
void USART1_IRQHandler(void)
{
	uint8_t temp;
	if(SET == usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(USART1, USART_INT_FLAG_RBNE);
		temp = usart_data_receive(USART1);
	}  
	AddDataToQueue(temp,(typQueuePoint *)&PaytefInBufferPoint,(uint8_t *)&PaytefInBuffer);
	
}

