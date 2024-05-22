#include "touchscreen.h"

/**
*@brief: 投币机串口初始化
*@param  波特率：9600
*@retval NONE
*/
void touchscreen_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	//给投币机供电需要打开PD3,并设置为高电平
	rcu_periph_clock_enable(TOUCHSCREEN_USART_RCC);
	//PC12:TX  PD2:RX
	gpio_init(TOUCHSCREEN_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, TOUCHSCREEN_USART_TX_PIN);
	gpio_init(TOUCHSCREEN_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, TOUCHSCREEN_USART_RX_PIN);
	//供电管脚初始化并拉高
	gpio_init(TOUCHSCREEN_POWER_GPIO, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, TOUCHSCREEN_POWER_PIN);
	gpio_bit_set(TOUCHSCREEN_POWER_GPIO, TOUCHSCREEN_POWER_PIN);
	
	//配置COIN_USART的工作参数
	usart_deinit(TOUCHSCREEN_USART);
	usart_baudrate_set(TOUCHSCREEN_USART, 115200U);        //波特率
	usart_parity_config(TOUCHSCREEN_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(TOUCHSCREEN_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(TOUCHSCREEN_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(TOUCHSCREEN_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(TOUCHSCREEN_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(TOUCHSCREEN_USART);
	
	usart_interrupt_enable(TOUCHSCREEN_USART, USART_INT_RBNE);
  nvic_irq_enable(USART2_IRQn,2,1);
}

/**
*@brief: COIN_USART发送字符串
*@param data：待发送字符串指针
*@param datalen：待发送字符串长度
*@retval NONE
*/
void touchscreen_uart_send_data(const uint8_t *data,uint16_t datalen)
{
	uint32_t i = 0;
	for(i=0;i<datalen;i++)
	{
		usart_data_transmit(TOUCHSCREEN_USART, *data++);	
		while(usart_flag_get(TOUCHSCREEN_USART, USART_FLAG_TBE)==RESET);
	}
}

//TOUCHSCREEN_USART接收中断
void USART2_IRQHandler(void)
{
	if(SET == usart_interrupt_flag_get(USART2, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(USART2, USART_INT_FLAG_RBNE);
//		temp = usart_data_receive(USART2);		
	}
}

void SendTouchScreenData()
{
	uint8_t length=0,i=0;
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_FRAME_HEADER1;
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_FRAME_HEADER2;
	i++;//长度先不填写
	TouchScreenOutBuffer[i++] = TOUCHSCREEN_FRAME_HEADER3;
	
	TouchScreenOutBuffer[i++] = 0x00;
	TouchScreenOutBuffer[i++] = 0x00;
	//suction pressure
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[0][1]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[0][1];
	//air pressure
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[1][1]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[1][1];
	//water pressure
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[2][1]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[2][1];
	//internal temperture
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[3][1]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[3][1];
	//external temperture 
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[4][1]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[4][1];
	//mci internal temperture 
	TouchScreenOutBuffer[i++] = (uint8_t)(SensorData[5][1]>>8);
	TouchScreenOutBuffer[i++] = (uint8_t)SensorData[5][1];

	length = i;
	TouchScreenOutBuffer[2] = length-3;
#ifdef DEBUG_SCREEN
	printf("send touch screen data\r\n");
#endif	
	touchscreen_uart_send_data(TouchScreenOutBuffer,length);
}




