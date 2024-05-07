#include "master_mcu.h"

void (*Execute[32])(void);

void InitSoftWare()
{
	//初始化任务
//	Execute[SEND_COIN_COMMAND-1]=ProccessCoinCommand;
//	Execute[CHECK_COIN_UART_BUFFER-1]=ProccessCoinUARTInBuffer;
//	Execute[SEND_PAYTEF_COMMAND-1]=SendPaytefCommand;
//	Execute[CHECK_PAYTEF_UART_BUFFER-1]=ProccessPaytefUARTInBuffer;
	Execute[SEND_4G_COMMAND-1]=Proccess4GModuleCommand;
	Execute[CHECK_4G_UART_BUFFER-1]=Proccess4GModuleUARTInBuffer;
//	Execute[SEND_DAM_COMMAND-1]=RequestSensorCommand;
//	Execute[CHECK_DAM_BUFFER-1]=ProcessSensorData;
	
	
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
	ucModule4GCommandCounter=5;
	ucModule4GOverTimeCount=0;
	ucModule4GOverTimeIndex=0;
	ucServerIPLen=0;
	ucServerPortLen=0;

	MemoryCopy((uint8_t *)Module4GConfig.SeralNumber,ucDefaultSerialNumber,sizeof(ucDefaultSerialNumber));
	MemoryCopy((uint8_t *)Module4GConfig.SeverIP,ucDefaultServerIP,sizeof(ucDefaultServerIP));
	MemoryCopy((uint8_t *)Module4GConfig.SeverPort,ucDefaultServerPort,sizeof(ucDefaultServerPort));


	//SPI通讯传感器数据
	MemorySet((uint8_t *)&DAMInBuffer,0,sizeof(DAMInBuffer));

	DAMInBufferPoint.Head=0;
	DAMInBufferPoint.Tail=0;
	DAMInBufferPoint.QueueLen=0;
	DAMInBufferPoint.Len=EVENT_QUEUE_LENGTH;

	ucQuerySlaveNoResponseCount = 0;




	ResetNayaxUnit();
	
	
	/*临时*/
	runConfig.ui16AdBlueFlowDelayCount=DEFAULT_FLOW_DELAY_COUNT;
	/*     */
}

void master_mcu_main()
{
	uint8_t head,tail;
	enum EventId eventID;	
	
	Master_IO_Init();
	coin_uartx_init();
	paytef_uartx_init();
	module_4g_uartx_init();			
	InitSoftWare();
	TIMx_Init();
#ifdef DEBUG_MAIN
	debug_uartx_init();
	printf("systemInit\r\n");
	printf("SeralNumber:%s\r\n",Module4GConfig.SeralNumber);
	printf("SeverIP:%s\r\n",Module4GConfig.SeverIP);
	printf("SeverPort:%s\r\n",Module4GConfig.SeverPort);
#endif	

#ifdef DEBUG_MAIN
	gpio_init(GPIOC, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_0);
	gpio_bit_reset(GPIOC, GPIO_PIN_0);	
#endif	
	for(;;)
	{	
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
