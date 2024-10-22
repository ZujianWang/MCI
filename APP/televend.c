#include "televend.h"

/**
*@brief: 读卡器串口初始化
*@param  波特率：115200
*@retval NONE
*/
void televend_uartx_init(void)
{
	/* 初始化时钟和对应的io口 */	
	rcu_periph_clock_enable(TELEVEND_USART_RCC);

	//PA2:RX  PA3:TX
	gpio_init(TELEVEND_USART_TX_GPIO, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, TELEVEND_USART_TX_PIN);
	gpio_init(TELEVEND_USART_RX_GPIO, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, TELEVEND_USART_RX_PIN);
	
	//配置TELEVEND_USART的工作参数
	usart_deinit(TELEVEND_USART);
	usart_baudrate_set(TELEVEND_USART, 115200U);        //波特率
	usart_parity_config(TELEVEND_USART, USART_PM_NONE); //无奇偶校验
	usart_word_length_set(TELEVEND_USART, USART_WL_8BIT); //bit长度
	usart_stop_bit_set(TELEVEND_USART, USART_STB_1BIT);   //停止位
	usart_transmit_config(TELEVEND_USART, USART_TRANSMIT_ENABLE); //使能发送
	usart_receive_config(TELEVEND_USART, USART_RECEIVE_ENABLE);   //使能接收	
	usart_enable(TELEVEND_USART);
	
	usart_interrupt_enable(TELEVEND_USART, USART_INT_RBNE);
  nvic_irq_enable(USART1_IRQn,0,1);
}

/**
*@brief: TELEVEND_USART发送一个字节
*@param data：待发送字节
*@retval NONE
*/
void televend_uart_send_byte(uint8_t data)
{
	usart_data_transmit(TELEVEND_USART, data);	
	while(usart_flag_get(TELEVEND_USART, USART_FLAG_TBE)==RESET);
}

/**
*@brief: TELEVEND_USART发送字符串
*@param data：待发送字符串指针
*@param datalen：待发送字符串长度
*@retval NONE
*/
void televend_uart_send_data(const uint8_t *data,uint16_t datalen)
{
	uint8_t i = 0;
#ifdef DEBUG_PAYTEF
		printf("TX:%d\t",datalen);
		for(i=0;i<datalen;i++)
		{
			uint8_t dataValue=TelevendOutBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n");
#endif
	for(i=0;i<datalen;i++)
	{
		televend_uart_send_byte(*data++);
	}
}

//TELEVEND_USART接收中断
void USART1_IRQHandler(void)
{
	uint8_t temp;
	if(SET == usart_interrupt_flag_get(USART1, USART_INT_FLAG_RBNE))
	{
		usart_interrupt_flag_clear(USART1, USART_INT_FLAG_RBNE);
		temp = usart_data_receive(USART1);
	}  
	AddDataToQueue(temp,(typQueuePoint *)&TelevendInBufferPoint,(uint8_t *)&TelevendInBuffer);	
}

void GenerateMultiPulseArray(uint16_t adBlueValue)
{
	uint8_t j,pulseIndex=0,valueIndex=0;
	uint8_t isFoundFirstPulse=FALSE;
	uint16_t usedValue=0;

	MemorySet((uint8_t *)&ucMultiChannelPulses,0,5*10);
	while(adBlueValue>0)
	{
		uint8_t value=adBlueValue/ucCoinTypeValues[valueIndex];
		uint8_t channelIndex=ucCoinTypeValueChannel[valueIndex]-2;
		pulseIndex=0;
		for (j=0;j<value;j++)
		{
			pulseIndex+=1;
			ucMultiChannelPulses[pulseIndex][channelIndex]=1;
			if(!isFoundFirstPulse)
			{
        isFoundFirstPulse=TRUE;
				ucMultiPulseIndex=pulseIndex;
				ucMultipulseCoinIndex=channelIndex;
			}
		}
		usedValue=value*ucCoinTypeValues[valueIndex];
		if (adBlueValue>usedValue)
		{
			adBlueValue=adBlueValue-usedValue;
		}
		else
		{
			adBlueValue=0;
		}
		valueIndex++;
	}
}

void SetMciTime(uint8_t* televendTime)
{
	uint8_t timeData[8];
	uint16_t year = televendTime[0] + 2000;
	timeData[0] = (uint8_t)(year/100);//年高位
	timeData[1] = year%100;		//年低位
	timeData[2] = televendTime[1];//月
	timeData[3] = televendTime[2];//日
	timeData[4] = 1;
	timeData[5] = televendTime[3];//时
	timeData[6] = televendTime[4];//分
	timeData[7] = televendTime[5];//秒
	RTC_Set(timeData);	
	
#ifdef DEBUG_MAIN
	printf("Time：%02d%02d/%02d/%02d.%02d:%02d:%02d\r\n",timeData[0],timeData[1],timeData[2],timeData[3],timeData[5],timeData[6],timeData[7]);
#endif	
	
}
