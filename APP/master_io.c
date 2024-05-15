#include "master_io.h"

uint8_t COIN_CHANNEL[6];
	
void Master_IO_Init()
{
	uint8_t i;
	rcu_periph_clock_enable(RCU_AF);
	rcu_periph_clock_enable(RCU_GPIOA);
	rcu_periph_clock_enable(RCU_GPIOB);
	rcu_periph_clock_enable(RCU_GPIOC);
	rcu_periph_clock_enable(RCU_GPIOD);
	rcu_periph_clock_enable(RCU_GPIOE);
	rcu_periph_clock_enable(RCU_GPIOF);
	rcu_periph_clock_enable(RCU_GPIOG);
	
	//脉冲输出引脚初始化
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_5);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_8);
	gpio_init(GPIOE, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_9);
	
	//Adblue显示灯
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_1);
	gpio_bit_set(GPIOC, GPIO_PIN_1);	
	
	//RST slave mcu  PD4
	gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_4);
	gpio_bit_set(GPIOD, GPIO_PIN_4);

	//显示屏供电
	gpio_init(GPIOD, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
	gpio_bit_set(GPIOD, GPIO_PIN_3);

	//Flow_detect	
//	gpio_init(GPIOC, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, GPIO_PIN_3);
//	nvic_irq_enable(EXTI3_IRQn, 2, 0);
//	exti_init(EXTI_3, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
//	exti_interrupt_flag_clear(EXTI_1);
	
	//parameter
	gpio_init(GPIOE, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ, GPIO_PIN_11);
	nvic_irq_enable(EXTI10_15_IRQn, 2, 0);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_11);
	exti_init(EXTI_11, EXTI_INTERRUPT, EXTI_TRIG_RISING);
	exti_interrupt_flag_clear(EXTI_11);
	
	//Coin Alarm
	gpio_init(GPIOE, GPIO_MODE_IPD, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
	nvic_irq_enable(EXTI10_15_IRQn, 2, 0);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_6);
	exti_init(EXTI_6, EXTI_INTERRUPT, EXTI_TRIG_RISING);
	exti_interrupt_flag_clear(EXTI_6);	
	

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

void RESET_SLAVE_MCU()
{
	gpio_bit_set(GPIOD, GPIO_PIN_4);
	RequestData(5);
	gpio_bit_reset(GPIOD, GPIO_PIN_4);
}


//流量检测
void EXTI_3_IRQHandler(void)
{
//    if (RESET != exti_interrupt_flag_get()) {
//        exti_interrupt_flag_clear();
//    }
}

void EXTI10_15_IRQHandler(void)
{
	if (exti_interrupt_flag_get(EXTI_11) == SET)
	{
		exti_interrupt_flag_clear(EXTI_11);
		ucIsParameterMode = TRUE;
		AddDataToQueue(CHECK_PARA_SPI_BUFFER, (typQueuePoint*)&EventQueuePoint, (uint8_t*)&EventQueue);
	}
	else if (exti_interrupt_flag_get(EXTI_6) == SET)
	{
		exti_interrupt_flag_clear(EXTI_6);
		ucModule4GSubCommand = Sever_Alarm;
		timer_enable(TIMER4);
		rtc_interrupt_disable(RTC_INT_SECOND);
#ifdef DEBUG_MAIN		
		printf("Connecting Server Alarm\r\n");		
#endif
	}		

}