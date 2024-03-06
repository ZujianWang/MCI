#include "coin_usart.h"

uint8_t CoinInBuffer[IN_BUFFER_LENGTH];
uint8_t CoinOutBuffer[OUT_BUFFER_LENGTH];

typQueuePoint CoinInBufferPoint;

/**
*@brief: 投币机串口初始化
*@param  波特率：9600
*@retval NONE
*/
void coin_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	//给投币机供电需要打开PB5,并设置为高电平
	rcu_periph_clock_enable(COIN_USART_RCC);
	rcu_periph_clock_enable(COIN_USART_TX_RCC);
	rcu_periph_clock_enable(COIN_USART_RX_RCC);
	rcu_periph_clock_enable(COIN_POWER_RCC);
	//PC12:TX  PD2:RX
	gpio_init(COIN_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, COIN_USART_TX_PIN);
	gpio_init(COIN_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, COIN_USART_RX_PIN);
	//供电管脚初始化并拉高
	gpio_init(COIN_POWER_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, COIN_POWER_PIN);
	gpio_bit_set(COIN_POWER_GPIO, COIN_POWER_PIN);
	
	//配置COIN_USART的工作参数
	usart_deinit(COIN_USART);
	usart_baudrate_set(COIN_USART, 9600U);        //波特率
	usart_parity_config(COIN_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(COIN_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(COIN_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(COIN_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(COIN_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(COIN_USART);
}


/**
*@brief: COIN_USART发送一个字节
*@param data：待发送字节
*@retval NONE
*/
void coin_uart_send_byte(uint8_t data)
{
	usart_data_transmit(COIN_USART, data);	
	while(usart_flag_get(COIN_USART, USART_FLAG_TBE)==RESET);
}

/**
*@brief: COIN_USART发送字符串
*@param data：待发送字符串指针
*@param datalen：待发送字符串长度
*@retval NONE
*/
void coin_uart_send_data(uint8_t *data,uint16_t datalen)
{
	uint32_t i = 0;
	for(i=0;i<datalen;i++)
	{
		coin_uart_send_byte(*data++);
	}
}

//COIN_USART就收中断
void UART4_IRQHandler(void){
	uint8_t temp;
	if(SET == usart_interrupt_flag_get(UART4, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(UART4, USART_INT_FLAG_RBNE);
		temp = usart_data_receive(UART4);
		AddDataToQueue(temp,(typQueuePoint *)&CoinInBufferPoint,(uint8_t *)&CoinInBuffer);
	}
	coin_uart_send_data(CoinInBuffer,CoinInBufferPoint.QueueLen);
	ClearQueue((typQueuePoint *)&CoinInBufferPoint);
}
void myUART_data_transmit(uint32_t uart_port, char *cmd) 
{
    uint16_t tx_str;
    while(1)
    {
        tx_str = *cmd++;
        if(tx_str == 0) break;
        usart_data_transmit(uart_port, tx_str);
        while(RESET == usart_flag_get(uart_port, USART_FLAG_TBE));
    }
}
