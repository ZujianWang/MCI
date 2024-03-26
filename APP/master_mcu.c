#include "master_mcu.h"

void (*Execute[32])(void);

void Init_Fwdgt()
{
	rcu_osci_on(RCU_IRC40K);
	fwdgt_write_enable();
	fwdgt_config(0xFFFU,FWDGT_PSC_DIV16);//820*2ms重启
	fwdgt_enable();
}

void InitSoftWare()
{
	//初始化投币机接收队列
	CoinInBufferPoint.Head=0;
	CoinInBufferPoint.Tail=0;
	CoinInBufferPoint.QueueLen=0;
	CoinInBufferPoint.Len=IN_BUFFER_LENGTH;
	//初始化投币机发送队列
	PaytefInBufferPoint.Head=0;
	PaytefInBufferPoint.Tail=0;
	PaytefInBufferPoint.QueueLen=0;
	PaytefInBufferPoint.Len=OUT_BUFFER_LENGTH;
	//初始化投币机数据缓冲队列
	ucCoinInBufferPoint.Head=0;
	ucCoinInBufferPoint.Tail=0;
	ucCoinInBufferPoint.QueueLen=0;
	ucCoinInBufferPoint.Len=sizeof(ucCoinDataBuffer);
	//事件队列初始化
	EventQueuePoint.Head=0;
	EventQueuePoint.Tail=0;
	EventQueuePoint.QueueLen=0;
	EventQueuePoint.Len=EVENT_QUEUE_LENGTH;
	//读卡器命令队列初始化
	PaytefCommandBufferPoint.Head=0;
	PaytefCommandBufferPoint.Tail=0;
	PaytefCommandBufferPoint.QueueLen=0;
	PaytefCommandBufferPoint.Len=EVENT_QUEUE_LENGTH;
	//读卡器接收队列初始化
	PaytefInBufferPoint.Head=0;
	PaytefInBufferPoint.Tail=0;
	PaytefInBufferPoint.QueueLen=0;
	PaytefInBufferPoint.Len=IN_BUFFER_LENGTH;
	
	
	
	//初始化枚举变量
	ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
	ucControlCardReaderStatus=ALL_DEVICE_NORMAL_STATUS;
	ucPCLCommandStatus=PCL_COMMAND_UNKNOWN;
	ucCoinResponseStatus=TRUE;
	ucPulseOutType=PULSE_OUT_NA;
	ucRelayOutputStatus=FALSE;
	ucIsMultiPulseAdBlueMode=FALSE;

	
	//初始化任务
	Execute[SEND_COIN_COMMAND-1]=ProccessCoinCommand;
	Execute[CHECK_COIN_UART_BUFFER-1]=ProccessCoinUARTInBuffer;
	Execute[SEND_PAYTEF_COMMAND-1]=SendPaytefCommand;
	Execute[CHECK_PAYTEF_UART_BUFFER-1]=ProccessPaytefUARTInBuffer;


	//初始化变量
	MemorySet((uint8_t *)&ucCoinDataBuffer,0,sizeof(ucCoinDataBuffer));
	MemorySet((uint8_t *)&ucCoinInBuffer,0,sizeof(ucCoinInBuffer));
	MemorySet((uint8_t *)&EventQueue,0,sizeof(EventQueue));
	MemoryCopy((uint8_t *)&ucCoinChannelReply,(uint8_t *)&ucDefaultCoinChannelReply,sizeof(ucDefaultCoinChannelReply));
	
	ucQueryCoinNoResponseCount=0;
	ucCoinNoResponseCount=0;
	ucTotalCardCount=0;
	ucCurrentCoinIndex=0;
	ucUnsendCardCount=0;
	ucCoinOutChannel=0;
	ucSendCoinCommandIndex=0;
	ucMultiPulseDelay=0;
	
	ucMultiPulseIndex=0;
	ucMultipulseCoinIndex=0;
	
	ui16PulseOutTimerIndex=0xFFFF;
	ui16PulseOutTimerCount=PULSE_OUT_TIMER_COUNT;

	ResetNayaxUnit();
}

void master_mcu_main(struct  master_global_vars_t *p_glob)
{
	uint8_t head,tail;
	uint8_t eventID;	
	
//	Init_Fwdgt();
	nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
#ifdef DEBUG
	debug_uartx_init();
	TIM1_Init();
	printf("systemInit\r\n");
#endif
	Master_IO_Init();	
	coin_uartx_init();
	paytef_uartx_init();
	InitSoftWare();
	TIMx_Init();
#ifdef DEBUG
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
#ifdef DEBUG
			//打印当前事件ID
			gpio_bit_write(GPIOC, GPIO_PIN_0,(1-gpio_output_bit_get(GPIOC, GPIO_PIN_0)));
			TIM1_DelayMs(500);
#endif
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
					//喂狗操作//
					//EXT_WD_TOGGLE
				}
				if(head>=EventQueuePoint.Len)
					head=0;		
			}while(head!=tail);
			EventQueuePoint.Head=tail;
			EventQueuePoint.QueueLen=0;
		}		
	}
}
