#include "paytef_usart.h"

///**
//*@brief: 投币机串口初始化
//*@param  波特率：9600
//*@retval NONE
//*/
//void coin_uartx_init(void)
//{
//	/* 初始化时钟和对应的io口 */	//给投币机供电需要打开PB5,并设置为高电平
//	rcu_periph_clock_enable(COIN_USART_RCC);
//	rcu_periph_clock_enable(COIN_USART_TX_RCC);
//	rcu_periph_clock_enable(COIN_USART_RX_RCC);
//	rcu_periph_clock_enable(COIN_POWER_RCC);
//	//PC12:TX  PD2:RX
//	gpio_init(COIN_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, COIN_USART_TX_PIN);
//	gpio_init(COIN_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, COIN_USART_RX_PIN);
//	//供电管脚初始化并拉高
//	gpio_init(COIN_POWER_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, COIN_POWER_PIN);
//	gpio_bit_set(COIN_POWER_GPIO, COIN_POWER_PIN);
//	
//	//配置COIN_USART的工作参数
//	usart_deinit(COIN_USART);
//	usart_baudrate_set(COIN_USART, 9600U);        //波特率
//	usart_parity_config(COIN_USART, USART_PM_NONE); //无奇偶校验
//	usart_word_length_set(COIN_USART, USART_WL_8BIT); //bit长度
//	usart_stop_bit_set(COIN_USART, USART_STB_1BIT);   //停止位
//	usart_transmit_config(COIN_USART, USART_TRANSMIT_ENABLE); //使能发送
//	usart_receive_config(COIN_USART, USART_RECEIVE_ENABLE);   //使能接收	
//	usart_enable(COIN_USART);
//	
//	usart_interrupt_enable(COIN_USART, USART_INT_RBNE);
//  nvic_irq_enable(UART4_IRQn,2,4);
//}


///**
//*@brief: COIN_USART发送一个字节
//*@param data：待发送字节
//*@retval NONE
//*/
//void coin_uart_send_byte(uint8_t data)
//{
//	usart_data_transmit(COIN_USART, data);	
//	while(usart_flag_get(COIN_USART, USART_FLAG_TBE)==RESET);
//}

///**
//*@brief: COIN_USART发送字符串
//*@param data：待发送字符串指针
//*@param datalen：待发送字符串长度
//*@retval NONE
//*/
//void coin_uart_send_data(const uint8_t *data,uint16_t datalen)
//{
//	uint32_t i = 0;
//	for(i=0;i<datalen;i++)
//	{
//		coin_uart_send_byte(*data++);
//	}
//}

////COIN_USART接收中断
//void UART4_IRQHandler(void){
//	uint8_t temp;
//	
//	uint8_t defaultLength=0;
//	if(SET == usart_interrupt_flag_get(UART4, USART_INT_FLAG_RBNE))
//	{
//		usart_interrupt_flag_clear(UART4, USART_INT_FLAG_RBNE);
//		temp = usart_data_receive(UART4);
//		
//		/*		投币器处于什么状态时禁用*/
//		if(ucControlCardReaderStatus==COIN_VALIDATOR_STOP)
//		{
//			return;
//		}
//		AddDataToQueue(temp,(typQueuePoint *)&CoinInBufferPoint,(uint8_t *)&CoinInBuffer);
//	}
////#ifdef DEBUG
////	printf("DATA:%02d\r\n",temp);
////#endif	
//	if(ucCoinValidatorStatus==QUERY_COIN_VALIDATOR)
//	{
//		defaultLength=sizeof(ucDefaultCoinBytes);
//	}
//	else if(ucCoinValidatorStatus==INITIALIZE_COIN_VALIDATOR)
//	{
//		if (ucPCLCommandStatus==PCL_COMMAND_ENABLED || ucPCLCommandStatus==PCL_COMMAND_UNKNOWN)
//		{
//			defaultLength=4;
//		}
//		else
//		{
//			defaultLength=6;
//		}
//	}
//	else
//	{
//		defaultLength=sizeof(ucCoinChannelReply);
//	}
//	if(CoinInBufferPoint.QueueLen>=defaultLength)
////	{
////		if(ucCoinValidatorStatus==QUERY_COIN_VALIDATOR)
////		{
////			ucCoinValidatorStatus=ucCoinValidatorStatus;
////		}
////		if(CoinInBuffer[0]==COIN_FRAME_HEADER1)
////		{
////			AddDataToQueue(CHECK_COIN_UART_BUFFER, (typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);
////		}
////		else if(CoinInBufferPoint.QueueLen>=defaultLength+1)
////		{
//			AddDataToQueue(CHECK_COIN_UART_BUFFER, (typQueuePoint *)&EventQueuePoint,(uint8_t *)&EventQueue);                    
////		}
////	}	
//}

