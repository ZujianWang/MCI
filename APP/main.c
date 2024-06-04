#include "gd32f30x.h"
#include "systick.h"
#include "master_io.h"
#include "master_rtc.h"
#include "coin.h"
#include "paytef.h"
#include "4G_module.h"
#include "touchscreen.h"
#include "parameter_spi.h"
#include "temperatureSensor.h"
#include "Internal_flash.h"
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
	runConfig.ConnectTime[0] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ":");
	pStart = pEnd+1;
	runConfig.ConnectTime[1] = atoi(pStart);
}
void GetVersionValue()
{
	uint8_t *pStart = (uint8_t *)&MCI2_MasterMCU_Version;
	uint8_t *pEnd;
	ucVersionValue[0] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ".");
	pStart = pEnd+1;
	ucVersionValue[1] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ".");
	pStart = pEnd+1;
	ucVersionValue[2] = atoi(pStart);
}

void GenerateDefalutRunConfig(_Bool isReadFromFlash)
{
	if(isReadFromFlash)
	{
		runConfig.CardSum = FlashConfig.CardSum;
		runConfig.CoinSum = FlashConfig.CoinSum;
		runConfig.ucIsDebugMode = FlashConfig.ucIsDebugMode;
		runConfig.DeviceType = FlashConfig.DeviceType;
		runConfig.Module4GContinousConnection = FlashConfig.Module4GContinousConnection;
		runConfig.DAMQueryDelaySec = FlashConfig.DAMQueryDelaySec;
		
		MemoryCopy((uint8_t *)runConfig.SeralNumber,FlashConfig.SeralNumber,sizeof(FlashConfig.SeralNumber));
		MemoryCopy((uint8_t *)runConfig.DomainAddtion,FlashConfig.DomainAddtion,sizeof(FlashConfig.DomainAddtion));
		MemoryCopy((uint8_t *)runConfig.SeverIP,FlashConfig.SeverIP,sizeof(FlashConfig.SeverIP));
		MemoryCopy((uint8_t *)runConfig.SeverPort,FlashConfig.SeverPort,sizeof(FlashConfig.SeverPort));
		runConfig.ConnectTime[0] = FlashConfig.ConnectTime[0];
		runConfig.ConnectTime[1] = FlashConfig.ConnectTime[1];
		runConfig.ConnectTime[2] = FlashConfig.ConnectTime[2];
		runConfig.ConnectCount = FlashConfig.ConnectCount;
		
		MemoryCopy((uint8_t *)runConfig.PassWord,FlashConfig.PassWord,sizeof(FlashConfig.PassWord));
	}
	else
	{
		runConfig.CardSum = 0;
		runConfig.CoinSum = 0;
		runConfig.ucIsDebugMode = FALSE;
		runConfig.DeviceType = PAYTEF;
		runConfig.Module4GContinousConnection = FALSE;
		runConfig.DAMQueryDelaySec = 1;
		
		MemoryCopy((uint8_t *)runConfig.SeralNumber,ucDefaultSerialNumber,strlen(ucDefaultSerialNumber));
		MemoryCopy((uint8_t *)runConfig.DomainAddtion,ucDefaultDomainAddtion,strlen(ucDefaultDomainAddtion));
		MemoryCopy((uint8_t *)runConfig.SeverIP,ucDefaultServerIP,strlen(ucDefaultServerIP));
		MemoryCopy((uint8_t *)runConfig.SeverPort,ucDefaultServerPort,strlen(ucDefaultServerPort));
		MemoryCopy((uint8_t *)runConfig.PassWord,ucDefaultPassWord,strlen(ucDefaultPassWord));
		SetConnectTime();
		runConfig.ConnectCount = 1;
	}
}
void GenerateDefalutFlashAndRunConfig()
{
	uint32_t temp=0;
	temp = FMC_READ(FLASH_FRAME_ADDR);
	if(temp == FLASH_FRAME_VALUE)
	{
		flash_updata_read_frame();
		GenerateDefalutRunConfig(TRUE);
		printf("load from flash\r\n");
	}
	else
	{
		GenerateDefalutRunConfig(FALSE);
		
		FlashConfig.FlashFrame = FLASH_FRAME_VALUE;
		MemoryCopy((uint8_t *)FlashConfig.PassWord,runConfig.PassWord,sizeof(FlashConfig.PassWord));
		FlashConfig.CardSum = runConfig.CardSum;
		FlashConfig.CoinSum = runConfig.CoinSum;
		FlashConfig.ucIsDebugMode = runConfig.ucIsDebugMode;
		FlashConfig.DeviceType = runConfig.DeviceType;
		FlashConfig.Module4GContinousConnection = runConfig.Module4GContinousConnection;
		FlashConfig.DAMQueryDelaySec = runConfig.DAMQueryDelaySec;
		
		MemoryCopy((uint8_t *)FlashConfig.SeralNumber,runConfig.SeralNumber,sizeof(FlashConfig.SeralNumber));
		MemoryCopy((uint8_t *)FlashConfig.DomainAddtion,runConfig.DomainAddtion,sizeof(FlashConfig.DomainAddtion));
		MemoryCopy((uint8_t *)FlashConfig.SeverIP,runConfig.SeverIP,sizeof(FlashConfig.SeverIP));
		MemoryCopy((uint8_t *)FlashConfig.SeverPort,runConfig.SeverPort,sizeof(FlashConfig.SeverPort));
		FlashConfig.ConnectTime[0] = runConfig.ConnectTime[0];
		FlashConfig.ConnectTime[1] = runConfig.ConnectTime[1];
		FlashConfig.ConnectTime[2] = runConfig.ConnectTime[2];
		FlashConfig.ConnectCount = runConfig.ConnectCount;
		flash_updata_write_frame();
		printf("first load\r\n");
	}
}

void InitSoftWare()
{
	//=============================初始化任务=========================================
	Execute[SEND_COIN_COMMAND-1]=ProccessCoinCommand;
	Execute[CHECK_COIN_UART_BUFFER-1]=ProccessCoinUARTInBuffer;
	Execute[SEND_PAYTEF_COMMAND-1]=SendPaytefCommand;
	Execute[CHECK_PAYTEF_UART_BUFFER-1]=ProccessPaytefUARTInBuffer;
	Execute[SEND_4G_COMMAND-1]=Proccess4GModuleCommand;
	Execute[CHECK_4G_UART_BUFFER-1]=Proccess4GModuleUARTInBuffer;
	Execute[SEND_DAM_COMMAND-1]=RequestDAMSensorCommand;
	Execute[CHECK_DAM_BUFFER-1]=ProcessDAMSensorData;
	Execute[SEND_TOUCHSREEN_DATA-1]=SendTouchScreenData;
	Execute[GET_TEMPERTURE_DATA-1]=GetTempertureData;
	Execute[CHECK_PARA_BUFFER-1]=ProcessTouchScreenUARTInBuffer;

	//事件队列初始化
	EventQueuePoint.Head=0;
	EventQueuePoint.Tail=0;
	EventQueuePoint.QueueLen=0;
	EventQueuePoint.Len=EVENT_QUEUE_LENGTH;
	MemorySet((uint8_t *)&EventQueue,0,EVENT_QUEUE_LENGTH);
	
	//============================投币机=========================================
	//初始化投币机接收队列
	CoinInBufferPoint.Head=0;
	CoinInBufferPoint.Tail=0;
	CoinInBufferPoint.QueueLen=0;
	CoinInBufferPoint.Len=IN_BUFFER_LENGTH;
	//初始化投币机数据队列
	ucCoinDataBufferPoint.Head=0;
	ucCoinDataBufferPoint.Tail=0;
	ucCoinDataBufferPoint.QueueLen=0;
	ucCoinDataBufferPoint.Len=sizeof(ucCoinDataBuffer);	

	MemorySet((uint8_t *)&CoinInBuffer,0,IN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&ucCoinDataBuffer,0,sizeof(ucCoinDataBuffer));
	MemorySet((uint8_t *)&COIN_CHANNEL,0,sizeof(COIN_CHANNEL));
	
	ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
	ucPulseOutType=PULSE_OUT_NA;
	ucSendCoinCommandIndex=0;
	ucQueryCoinNoResponseCount=0;
	ucCurrentCoinIndex=0;
	ucCoinOutChannel=0;
	ucCoinOutEnable=FALSE;
	ui16PulseOutTimerIndex=0xFFFF;
	ui16PulseOutTimerCount=PULSE_OUT_TIMER_COUNT;
	ucRelayOutputStatus=FALSE;

	//============================读卡器=========================================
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
	
	MemorySet((uint8_t *)&PaytefInBuffer,0,IN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&PaytefOutBuffer,0,OUT_BUFFER_LENGTH);	
	
	uiPaytefCommunicationID=0;
	ucMultiPulseDelay=0;
	ucMultiPulseIndex=0;
	ucMultipulseCoinIndex=0;
	ui16AdBlueFlowDelayCount=DEFAULT_FLOW_DELAY_COUNT;
	GetVersionValue();
	ResetNayaxUnit();
	
	//============================4G模块=======================================
	MemorySet((uint8_t *)&Module4GInBuffer,0,sizeof(Module4GInBuffer));
	MemorySet((uint8_t *)&Module4GOutBuffer,0,sizeof(Module4GOutBuffer));
	MemorySet((uint8_t *)&Module4GCommandBuffer,0,sizeof(Module4GCommandBuffer));

	Module4GInBufferPoint.Head=0;
	Module4GInBufferPoint.Tail=0;
	Module4GInBufferPoint.QueueLen=0;
	Module4GInBufferPoint.Len=IN_BUFFER_LENGTH;
	
	Module4GCommandBufferPoint.Head=0;
	Module4GCommandBufferPoint.Tail=0;
	Module4GCommandBufferPoint.QueueLen=0;
	Module4GCommandBufferPoint.Len=EVENT_QUEUE_LENGTH;
	
	ucModule4GCommand=0;
	ucModule4GSubCommand=0;
	ucModule4GCommandIndex=0;
	ucModule4GCommandCount=MODULE4G_COMMAND_DELAY;
	ucModule4GOverTimeCount=0;
	ucModule4GOverTimeIndex=0;
	ucTCPConnectDelayIndex = 0;
	ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
	MemorySet((uint8_t *)&Alarm,0,sizeof(Alarm));
	
	IsProcessReceive = FALSE;
	IsConnectServer = FALSE;
	processNextSubCommand = TRUE;
	ucTCPReceiveIndex = 0;
	ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;

	//==========================I2C通讯传感器数据=============================================
	MemorySet((uint8_t *)&DAMInBuffer,0,sizeof(DAMInBuffer));
	
	ucDAMCommandWaitIndex = 0;
	ucDAMCommandWaitCount = 3;
	ucQuerySlaveNoResponseCount = 0;
	MemorySet((uint8_t *)&SensorData,0,6*2);
	MemorySet((uint8_t *)&SSensorData,0,6);

	//============================RTC数据===============================================
	MemorySet((uint8_t *)&CurrentTime,0,sizeof(CurrentTime));
		
	
	//============================触摸屏参数===============================================
	MemorySet((uint8_t *)&TouchScreenOutBuffer,0,OUT_BUFFER_LENGTH);
	MemorySet((uint8_t *)&TouchScreenInBuffer,0,IN_BUFFER_LENGTH);
	
	TouchScreenInBufferPoint.Head=0;
	TouchScreenInBufferPoint.Tail=0;
	TouchScreenInBufferPoint.QueueLen=0;
	TouchScreenInBufferPoint.Len=IN_BUFFER_LENGTH;
	
	//touchScreen
	MemorySet((uint8_t *)TouchScreenRunConfig.IsDebugMod,0,sizeof(TouchScreenRunConfig.IsDebugMod));
	MemorySet((uint8_t *)TouchScreenRunConfig.DeviceType,0,sizeof(TouchScreenRunConfig.DeviceType));
	MemorySet((uint8_t *)TouchScreenRunConfig.Module4GContinnousConnect,0,sizeof(TouchScreenRunConfig.Module4GContinnousConnect));
	TouchScreenRunConfig.DAMConnectTime = 0;
	
	TouchScreenRunConfig.ServerPort = 0;
	TouchScreenRunConfig.ConnectHour = 0;
	TouchScreenRunConfig.ConnectMinute = 0;
	TouchScreenRunConfig.ConnectSec = 0;
	TouchScreenRunConfig.ConnectCount = 0;
	MemorySet((uint8_t *)TouchScreenRunConfig.SeralNumber,0,sizeof(TouchScreenRunConfig.SeralNumber));
	MemorySet((uint8_t *)TouchScreenRunConfig.Domainaddtion,0,sizeof(TouchScreenRunConfig.Domainaddtion));
	MemorySet((uint8_t *)TouchScreenRunConfig.SeverIp,0,sizeof(TouchScreenRunConfig.SeverIp));
	
	SendSensorDataIndex = 0;
	
	isPassWordMode = FALSE;
	PassWordCount = 0;
	PassWordDelayIndex = 0;
	isEnterPassWordScreen = FALSE;
	EnterPassWordDelayIndex = 0;
	isPassWordERR = FALSE;
	PassWordERRDelayIndex = 0;
	
	//falsh
	GenerateDefalutFlashAndRunConfig();
}

int main(void)
{
			uint32_t temp=0;
	
	uint8_t i;
	uint8_t head,tail;
	enum EventId eventID;	
	
	SystemInit();
	nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
	Init_Fwdgt();
	SPICommunicationInit();
	Master_IO_Init();
	coin_uartx_init();
	Master_Rtc_Init();
	paytef_uartx_init();
	module_4g_uartx_init();
	Master_DAM_I2C_Init();
	Temperture_IO_Init();
	touchscreen_uartx_init();
	TIMx_Init();
	RequestData(5000);
	debug_uartx_init();
	InitSoftWare();
	fwdgt_counter_reload();
	
#ifdef DEBUG_MAIN
	printf("systemInit\r\n");
	printf("CoinSum:%d\tCardSum:%d\r\n",runConfig.CoinSum,runConfig.CardSum);
	printf("ucIsDebugMode:%d\r\nDeviceType:%d\r\n",runConfig.ucIsDebugMode,runConfig.DeviceType);
	printf("Module4GContinousConnection:%d\r\nDAMQueryDelaySec:%d\r\n",runConfig.Module4GContinousConnection,runConfig.DAMQueryDelaySec);

	printf("SeralNumber:%s\r\n",runConfig.SeralNumber);
	printf("SeverIP:%s\r\n",runConfig.SeverIP);
	printf("SeverPort:%s\r\n",runConfig.SeverPort);
	printf("DomainAddtion:%s\r\n",runConfig.DomainAddtion);
	printf("ConnectTime:%02d:%02d:00\r\n",runConfig.ConnectTime[0],runConfig.ConnectTime[1]);
	printf("ConnectCount:%d\r\n",runConfig.ConnectCount);
	printf("Version:%02d.%02d.%02d\r\n",ucVersionValue[0],ucVersionValue[1],ucVersionValue[2]);
#endif	
	fwdgt_counter_reload();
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
					gpio_bit_write(GPIOC, GPIO_PIN_0,(1-gpio_output_bit_get(GPIOC, GPIO_PIN_0)));
					//喂狗操作//
					fwdgt_counter_reload();
				}
				if(head>=EventQueuePoint.Len)
					head=0;		
			}while(head!=tail);
			EventQueuePoint.Head=tail;
			EventQueuePoint.QueueLen=0;
			fwdgt_counter_reload();
		}
	}
}
