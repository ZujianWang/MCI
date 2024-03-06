#include "master_mcu.h"
extern typQueuePoint CoinInBufferPoint;

uint8_t defaultbuffer[7]={0x02,0x02,0x01,0xe7,0x00,0x00,0x14};

void InitSoftWare()
{
	//初始化投币机接收队列
		CoinInBufferPoint.Head=0;
		CoinInBufferPoint.Tail=0;
		CoinInBufferPoint.QueueLen=0;
		CoinInBufferPoint.Len=IN_BUFFER_LENGTH;
}

int master_mcu_main(struct  master_global_vars_t *p_glob)
{
	int i=0;
		
	coin_uartx_init();
	InitSoftWare();
	
	rcu_periph_clock_enable(RCU_GPIOE);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
	gpio_bit_reset(GPIOE, GPIO_PIN_9);
	while(1)
	{
		coin_uart_send_data(defaultbuffer,sizeof(defaultbuffer));
		myUART_data_transmit(UART4,"\r\n");
		for(i=0;i<999999;i++)
		gpio_bit_write(GPIOE, GPIO_PIN_9,!(gpio_output_bit_get(GPIOE, GPIO_PIN_9)));
	}
   return 0;
}
