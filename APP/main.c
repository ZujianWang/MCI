#include "gd32f30x.h"
#include "systick.h"
#include "master_io.h"
#include "master_rtc.h"
#include "coin.h"
#include "paytef.h"
#include "4G_module.h"
#include "parameter_spi.h"
#include "dam_i2c.h"
#include "timer.h"
#include "libarary.h"
#include "variables.h"
#include "stdio.h"
#include "stdint.h"

void (*Execute[32])(void);

void Init_Fwdgt()
{
	rcu_osci_on(RCU_IRC40K);
	fwdgt_write_enable();
	fwdgt_config(0xFFFU,FWDGT_PSC_DIV16);//820*2ms重启
	fwdgt_write_disable();
	fwdgt_enable();
}

void SetConnectTime()
{
	uint8_t *pStart = (uint8_t *)&ucDefaultConnectTime[0];
	uint8_t *pEnd;
	Module4GConfig.ConnectTime[0] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ":");
	pStart = pEnd+1;
	Module4GConfig.ConnectTime[1] = atoi(pStart);
}

void InitSoftWare()
{
	//初始化任务
	Execute[SEND_COIN_COMMAND-1]=ProccessCoinCommand;
	Execute[CHECK_COIN_UART_BUFFER-1]=ProccessCoinUARTInBuffer;
//	Execute[SEND_PAYTEF_COMMAND-1]=SendPaytefCommand;
//	Execute[CHECK_PAYTEF_UART_BUFFER-1]=ProccessPaytefUARTInBuffer;
//	Execute[SEND_4G_COMMAND-1]=Proccess4GModuleCommand;
//	Execute[CHECK_4G_UART_BUFFER-1]=Proccess4GModuleUARTInBuffer;
	Execute[CHECK_PARA_SPI_BUFFER-1]=ProccessParameterUARTInBuffer;
//	Execute[SEND_DAM_COMMAND-1]=RequestSensorCommand;
//	Execute[CHECK_DAM_BUFFER-1]=ProcessSensorData;
//	
	
	//初始化投币机接收队列
	CoinInBufferPoint.Head=0;
	CoinInBufferPoint.Tail=0;
	CoinInBufferPoint.QueueLen=0;
	CoinInBufferPoint.Len=IN_BUFFER_LENGTH;
	//事件队列初始化
	EventQueuePoint.Head=0;
	EventQueuePoint.Tail=0;
	EventQueuePoint.QueueLen=0;
	EventQueuePoint.Len=EVENT_QUEUE_LENGTH;
	//初始化投币机数据队列
	ucCoinDataBufferPoint.Head=0;
	ucCoinDataBufferPoint.Tail=0;
	ucCoinDataBufferPoint.QueueLen=0;
	ucCoinDataBufferPoint.Len=sizeof(ucCoinDataBuffer);
	
	MemorySet((uint8_t *)&EventQueue,0,EVENT_QUEUE_LENGTH);
	MemorySet((uint8_t *)&CoinInBuffer,0,IN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&ucCoinDataBuffer,0,sizeof(ucCoinDataBuffer));
	MemorySet((uint8_t *)&COIN_CHANNEL,0,sizeof(COIN_CHANNEL));
	ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
	ucSendCoinCommandIndex=0;
	ucCurrentCoinIndex=0;
	ucPulseOutType=PULSE_OUT_NA;
	ucCoinOutChannel=0;
	ui16PulseOutTimerCount=PULSE_OUT_TIMER_COUNT;
	ui16PulseOutTimerIndex=0xFFFF;
	ucCoinOutEnable=FALSE;
	ucRelayOutputStatus=FALSE;

	MemorySet((uint8_t *)&PaytefInBuffer,0,IN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&PaytefOutBuffer,0,OUT_BUFFER_LENGTH);
	
	//初始化读卡器接收队列
	PaytefInBufferPoint.Head=0;
	PaytefInBufferPoint.Tail=0;
	PaytefInBufferPoint.QueueLen=0;
	PaytefInBufferPoint.Len=IN_BUFFER_LENGTH;
	//初始化读卡器命令队列
	PaytefCommandBufferPoint.Head=0;
	PaytefCommandBufferPoint.Tail=0;
	PaytefCommandBufferPoint.QueueLen=0;
	PaytefCommandBufferPoint.Len=EVENT_QUEUE_LENGTH;
	
	ui16PaytefCommunicationID=0;
	ucBottonID=0;
	ucMultiPulseDelay=0;
	ucMultiPulseIndex=0;
	ucMultipulseCoinIndex=0;
	
	//4G模块
	MemorySet((uint8_t *)&Module4GInBuffer,0,sizeof(Module4GInBuffer));
	MemorySet((uint8_t *)&Module4GOutBuffer,0,sizeof(Module4GOutBuffer));

	EventQueuePoint.Head=0;
	EventQueuePoint.Tail=0;
	EventQueuePoint.QueueLen=0;
	EventQueuePoint.Len=EVENT_QUEUE_LENGTH;
	
	Module4GInBufferPoint.Head=0;
	Module4GInBufferPoint.Tail=0;
	Module4GInBufferPoint.QueueLen=0;
	Module4GInBufferPoint.Len=IN_BUFFER_LENGTH;
	
	ucModule4GCommand=2;
	ucModule4GSubCommand=0;
	ucModule4GCommandIndex=0;
	ucModule4GCommandCounter=10;
	ucModule4GOverTimeCount=0;
	ucModule4GOverTimeIndex=0;
	ucTCPConnectDelayIndex = 0;
	ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;

	SetConnectTime();
	MemoryCopy((uint8_t *)Module4GConfig.SeralNumber,ucDefaultSerialNumber,sizeof(ucDefaultSerialNumber));
	MemoryCopy((uint8_t *)Module4GConfig.SeverIP,ucDefaultServerIP,sizeof(ucDefaultServerIP));
	MemoryCopy((uint8_t *)Module4GConfig.SeverPort,ucDefaultServerPort,sizeof(ucDefaultServerPort));


	//I2C通讯传感器数据
	MemorySet((uint8_t *)&DAMInBuffer,0,sizeof(DAMInBuffer));
	
	ucDAMCommandWaitIndex = 0;
//	ucDAMCommandWaitCount = DAM_CMD_DELAY;
		ucDAMCommandWaitCount = 4;
	ucQuerySlaveNoResponseCount = 0;


	//SPI参数设置数据
	MemorySet((uint8_t *)&ParameterInBuffer,0,IN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&ParameterOutBuffer,0,OUT_BUFFER_LENGTH);

	ucParameterDataLen = 100;
	ucParameterNoResponseCount = 0;




	//debug
	ucIsDebugMode = TRUE;
	ucIsParameterMode = FALSE;

	ResetNayaxUnit();
	
	
	/*临时*/
	runConfig.ui16AdBlueFlowDelayCount=DEFAULT_FLOW_DELAY_COUNT;
	/*     */
}

int main(void)
{
	uint8_t i;
	uint8_t head,tail;
	enum EventId eventID;	
	
	SystemInit();
	nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
//	Init_Fwdgt();
	SPICommunicationInit();
	Master_IO_Init();
	coin_uartx_init();
	Master_Rtc_Init();
	paytef_uartx_init();
	module_4g_uartx_init();
	Master_DAM_I2C_Init();
	InitSoftWare();
	TIMx_Init();
//	RESET_SLAVE_MCU();
#ifdef DEBUG_MAIN
	debug_uartx_init();
	printf("systemInit\r\n");
	printf("SeralNumber:%s\r\n",Module4GConfig.SeralNumber);
	printf("SeverIP:%s\r\n",Module4GConfig.SeverIP);
	printf("SeverPort:%s\r\n",Module4GConfig.SeverPort);
	printf("ConnectTime:%02d:%02d:00\r\n",Module4GConfig.ConnectTime[0],Module4GConfig.ConnectTime[1]);
#endif	
	

#ifdef DEBUG_MAIN
//	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
//	gpio_bit_reset(GPIOB, GPIO_PIN_0);
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_bit_reset(GPIOC, GPIO_PIN_0);

//	gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_6);
//	gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_7);

#endif	
	for(;;)
	{	
//		uint8_t temp1,temp2;
//		temp1 = gpio_input_bit_get(GPIOB, GPIO_PIN_6);
//		temp2 = gpio_input_bit_get(GPIOB, GPIO_PIN_7);
//		printf("temp1:%d temp2:%d\r\n",temp1,temp2);
//		RequestData(50);
		
		
		head=EventQueuePoint.Head;
		tail=EventQueuePoint.Tail;
		if(head==tail)//若没有事件发生，则重新查询
		{
			eventID=0;
			continue;
		}
		else//有事件发生时查询事件并执行
		{
			do{
				eventID=EventQueue[head++];
				if(eventID<=0)
					break;
				else
					eventID--;
				if(Execute[eventID]!=0)
				{
					(Execute[eventID])();
#ifdef DEBUG_MAIN
			gpio_bit_write(GPIOC, GPIO_PIN_0,(1-gpio_output_bit_get(GPIOC, GPIO_PIN_0)));
#endif
					//喂狗操作//
					//fwdgt_counter_reload();
				}
				if(head>=EventQueuePoint.Len)
					head=0;		
			}while(head!=tail);
			EventQueuePoint.Head=tail;
			EventQueuePoint.QueueLen=0;
		}
	}
}
