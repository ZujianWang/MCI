#include "master_io.h"

uint8_t COIN_CHANNEL[6];
	
void Master_IO_Init()
{
	uint8_t i;
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);
	rcu_periph_clock_enable(RCU_GPIOE);
	rcu_periph_clock_enable(RCU_GPIOF);
	rcu_periph_clock_enable(RCU_GPIOG);
	
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
	
//	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_2);
//	gpio_bit_reset(GPIOC, GPIO_PIN_2);
	
	for(i=0;i<6;i++)
	{
		COIN_CHANNEL[i]=0;
	}
	coin_channel(COIN_CHANNEL);
}

void coin_channel(uint8_t *dataBuffer)
{
	uint8_t i=0;
	gpio_bit_write(GPIOC,GPIO_PIN_4,dataBuffer[i+5]);	//EURO2_CH6
	gpio_bit_write(GPIOC,GPIO_PIN_5,dataBuffer[i+4]);	//EURO1_CH5
	gpio_bit_write(GPIOB,GPIO_PIN_0,dataBuffer[i+3]);	//CENT50_CH4
	gpio_bit_write(GPIOB,GPIO_PIN_1,dataBuffer[i+2]);	//CENT20_CH3
	gpio_bit_write(GPIOE,GPIO_PIN_8,dataBuffer[i+1]);	//CENT10_CH2
	gpio_bit_write(GPIOE,GPIO_PIN_9,dataBuffer[i]);		//TOKEN_CH1
}

