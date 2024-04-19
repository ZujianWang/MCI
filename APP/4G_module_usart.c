#include "4G_module_usart.h"

/**
*@brief: 投币机串口初始化
*@param  波特率：9600
*@retval NONE
*/
void module_4g_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */
	rcu_periph_clock_enable(MODULE_4G_USART_RCC);
	//PC12:TX  PD2:RX
	gpio_init(MODULE_4G_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, MODULE_4G_USART_TX_PIN);
	gpio_init(MODULE_4G_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, MODULE_4G_USART_RX_PIN);
	
	//配置COIN_USART的工作参数
	usart_deinit(MODULE_4G_USART);
	usart_baudrate_set(MODULE_4G_USART, 9600U);        //波特率
	usart_parity_config(MODULE_4G_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(MODULE_4G_USART, USART_WL_8BIT); //bit长度
	usart_transmit_config(MODULE_4G_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_stop_bit_set(MODULE_4G_USART, USART_STB_1BIT);   //停止位
	usart_receive_config(MODULE_4G_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(MODULE_4G_USART);
	
	usart_interrupt_enable(MODULE_4G_USART, USART_INT_RBNE);
  nvic_irq_enable(USART0_IRQn,0,3);
}


///**
//*@brief: MODULE_4G_USART发送一个字节
//*@param data：待发送字节
//*@retval NONE
//*/
//void module_4g_send_byte(uint8_t data)
//{
//	usart_data_transmit(MODULE_4G_USART, data);	
//	while(usart_flag_get(MODULE_4G_USART, USART_FLAG_TBE)==RESET);
//}

///**
//*@brief: MODULE_4G_USART发送字符串
//*@param data：待发送字符串指针
//*@param datalen：待发送字符串长度
//*@retval NONE
//*/
//void module_4g_send_data(const uint8_t *data,uint16_t datalen)
//{
//	uint32_t i = 0;
//	for(i=0;i<datalen;i++)
//	{
//		module_4g_send_byte(*data++);
//	}
//}

void module_4g_data_transmit(char *cmd) 
{
    uint16_t tx_str;
    while(1)
    {
        tx_str = *cmd++;
        if(tx_str == 0) break;
        usart_data_transmit(USART0, tx_str);
        while(RESET == usart_flag_get(USART0, USART_FLAG_TBE));
    }
}

//COIN_USART接收中断
void USART0_IRQHandler(void)
{
	if(SET == usart_interrupt_flag_get(USART0, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(USART0, USART_INT_FLAG_RBNE);
//		temp = usart_data_receive(UART4);		
	}
}
