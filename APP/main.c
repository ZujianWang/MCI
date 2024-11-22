//APP1 160kb 80页  0x0800 0000-0x0802 7FFF //0x28000
//APP2 160kb 80页  0x0802 8000-0x0804 FFFF //0x28000
//APP3 160kb 80页  0x0805 0000-0x0807 7FFF //0x28000

//DATA 32kb  16页  0x0807 8000-0x0807 FFFF //0x8000
//第255页 2kb 	系统运行参数，4G参数
//第254页 2kb 	远程升级标志位
//第253页 2kb 	nayax屏幕显示参数

//20240601 初版完成
//20240620 更改slave wk2124芯片
//20240731 触摸屏、4G部分：APN设置从自动查询改为手动设置
//20240803 更改4G模块TCP连接流程，修改参数后重新进行TCP连接
//20241016 修改DAM传感器命令及传感器接口
//20241022 释放V10.02.01
//20241024 添加nayax文件，未完成参数保存进flash
//20241103 保存nayax参数至flash
//20241104 开始进行触摸屏设置参数（触摸屏待添加reset layout按钮，价格显示待优化）
//20241107 触摸屏添加恢复出厂设置功能
//20241113 释放V10.02.02
//20241115 取消投币通过paytef/nayax上传，改为使用4G上传，增加产品价格上传
//20241119 释放V10.02.03

#include "gd32f30x.h"
#include "systick.h"
#include "ota.h"
#include "master_io.h"
#include "master_rtc.h"
#include "coin.h"
#include "televend.h"
#include "paytef.h"
#include "nayax.h"
#include "4G_module.h"
#include "touchscreen.h"
#include "temperatureSensor.h"
#include "Internal_flash.h"
#include "wk2124.h"
#include "dam.h"
#include "timer.h"
#include "libarary.h"
#include "variables.h"
#include "stdio.h"
#include "stdlib.h"
#include "stdint.h"

void (*Execute[32])(void);

typedef  void (*pFunction)(void);
pFunction Jump_To_Application;
void Jump_to_APP(uint32_t app_addr)
{
    uint32_t JumpAddress;
#ifdef DEBUG_MAIN
	  printf("jump to app: %#x\r\n", app_addr);
#endif	
    /* Test if user code is programmed starting from address "APPLICATION_ADDRESS" */
    if (((*(volatile uint32_t*)app_addr) & 0x2FFE0000 ) == 0x20000000)      // 检查栈顶指针是否合法
    {
			//标志位更新
			update_ota_page(app_addr,TRUE);
			__set_PRIMASK(1);                                             //关总中断  0打开总中断
			JumpAddress = *(volatile uint32_t*) (app_addr + 4);    
			Jump_To_Application = (pFunction) JumpAddress;
//        printf("jump %#x success \r\n",FLASH_APP_ADDR);
			__set_MSP(*(volatile uint32_t*) app_addr);             //设置SP指针，复位指针
			Jump_To_Application();                                       //开始跳转
    }
    else
    {
#ifdef DEBUG_MAIN
        printf( "erorr [0x%08x]\r\n",(*(volatile uint32_t*)app_addr) );
#endif	    
		}  
}

void Init_Fwdgt()//初始化看门狗
{
	rcu_osci_on(RCU_IRC40K);
	fwdgt_write_enable();
	fwdgt_config(0xFFFU,FWDGT_PSC_DIV16);//819*2ms重启
	fwdgt_write_disable();
	fwdgt_enable();
}

void GetVersionValue()//获取当前版本号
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

void GetConnectTime()//获取初始时间
{
	uint8_t *pStart = (uint8_t *)&ucDefaultConnectTime[0];
	uint8_t *pEnd;
	runConfig.ConnectTime[0] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ":");
	pStart = pEnd+1;
	runConfig.ConnectTime[1] = atoi(pStart);
}

void GenerateDefalutRunConfig(_Bool isReadFromFlash)//获取运行设置初始参数
{
	if(isReadFromFlash)//从Flash中读取
	{
		runConfig.FlashFrame = FlashConfig.FlashFrame;
		runConfig.CardSum = FlashConfig.CardSum;
		runConfig.CoinSum = FlashConfig.CoinSum;
		runConfig.IsDebugMode = FlashConfig.IsDebugMode;
		runConfig.DeviceType = FlashConfig.DeviceType;
		runConfig.Module4GContinousConnection = FlashConfig.Module4GContinousConnection;
		runConfig.DAMQueryDelaySec = FlashConfig.DAMQueryDelaySec;
		
		MemoryCopy((uint8_t *)runConfig.SerialNumber,FlashConfig.SerialNumber,sizeof(FlashConfig.SerialNumber));
		MemoryCopy((uint8_t *)runConfig.DomainAddtion,FlashConfig.DomainAddtion,sizeof(FlashConfig.DomainAddtion));
		MemoryCopy((uint8_t *)runConfig.SeverIP,FlashConfig.SeverIP,sizeof(FlashConfig.SeverIP));
		MemoryCopy((uint8_t *)runConfig.SeverPort,FlashConfig.SeverPort,sizeof(FlashConfig.SeverPort));
		MemoryCopy((uint8_t *)runConfig.APN,FlashConfig.APN,sizeof(FlashConfig.APN));
		runConfig.ConnectTime[0] = FlashConfig.ConnectTime[0];
		runConfig.ConnectTime[1] = FlashConfig.ConnectTime[1];
		runConfig.ConnectTime[2] = FlashConfig.ConnectTime[2];
		runConfig.ConnectCount = FlashConfig.ConnectCount;
	}
	else//初始化参数
	{
		//赋初始值，出场时为非DEBUG模式，默认设备为PAYTEF,4G模块持续连接，设置默认域名等
		runConfig.FlashFrame = FLASH_FRAME_VALUE;
		runConfig.CardSum = 0;
		runConfig.CoinSum = 0;
		runConfig.IsDebugMode = FALSE;
		runConfig.DeviceType = PAYTEF;
		runConfig.Module4GContinousConnection = TRUE;
		runConfig.DAMQueryDelaySec = 1;
		
		MemoryCopy((uint8_t *)runConfig.SerialNumber,(uint8_t *)&ucDefaultSerialNumber[0],sizeof(ucDefaultSerialNumber));
		MemoryCopy((uint8_t *)runConfig.DomainAddtion,(uint8_t *)&ucDefaultDomainAddtion[0],sizeof(ucDefaultDomainAddtion));
		MemoryCopy((uint8_t *)runConfig.SeverIP,(uint8_t *)&ucDefaultServerIP[0],sizeof(ucDefaultServerIP));
		MemoryCopy((uint8_t *)runConfig.SeverPort,(uint8_t *)&ucDefaultServerPort[0],sizeof(ucDefaultServerPort));
		MemoryCopy((uint8_t *)runConfig.APN,(uint8_t *)&ucDefaultAPN,sizeof(ucDefaultAPN));
		GetConnectTime();
		runConfig.ConnectCount = 1;
	}
}
void GenerateDefalutFlashAndRunConfig()//获取运行设置初始参数，查看从flash读取还是赋初值
{
	uint32_t temp=0;
	temp = FMC_READ(FLASH_FRAME_ADDR);
	if(temp == FLASH_FRAME_VALUE)//从FLASH读取
	{
		flash_read_runconfig();
		GenerateDefalutRunConfig(TRUE);
		printf("RunSetting Load From Flash\r\n");
	}
	else
	{
		GenerateDefalutRunConfig(FALSE);
		
		FlashConfig.FlashFrame = FLASH_FRAME_VALUE;
		FlashConfig.CardSum = runConfig.CardSum;
		FlashConfig.CoinSum = runConfig.CoinSum;
		FlashConfig.IsDebugMode = runConfig.IsDebugMode;
		FlashConfig.DeviceType = runConfig.DeviceType;
		FlashConfig.Module4GContinousConnection = runConfig.Module4GContinousConnection;
		FlashConfig.DAMQueryDelaySec = runConfig.DAMQueryDelaySec;
		
		MemoryCopy((uint8_t *)FlashConfig.SerialNumber,runConfig.SerialNumber,sizeof(FlashConfig.SerialNumber));
		MemoryCopy((uint8_t *)FlashConfig.DomainAddtion,runConfig.DomainAddtion,sizeof(FlashConfig.DomainAddtion));
		MemoryCopy((uint8_t *)FlashConfig.SeverIP,runConfig.SeverIP,sizeof(FlashConfig.SeverIP));
		MemoryCopy((uint8_t *)FlashConfig.SeverPort,runConfig.SeverPort,sizeof(FlashConfig.SeverPort));
		MemoryCopy((uint8_t *)FlashConfig.APN,runConfig.APN,sizeof(FlashConfig.APN));
		FlashConfig.ConnectTime[0] = runConfig.ConnectTime[0];
		FlashConfig.ConnectTime[1] = runConfig.ConnectTime[1];
		FlashConfig.ConnectTime[2] = runConfig.ConnectTime[2];
		FlashConfig.ConnectCount = runConfig.ConnectCount;
		flash_update_runconfig();
		printf("RunSetting First Load\r\n");
	}
}

void InitSoftWare()
{
	uint8_t j;
	//=============================初始化任务=========================================
	Execute[SEND_COIN_COMMAND-1]=ProccessCoinCommand;
	Execute[CHECK_COIN_UART_BUFFER-1]=ProccessCoinUARTInBuffer;
	Execute[SEND_PAYTEF_COMMAND-1]=SendPaytefCommand;
	Execute[CHECK_PAYTEF_UART_BUFFER-1]=ProccessPaytefUARTInBuffer;
	Execute[SEND_NAYAX_COMMAND-1]=SendNayaxCommand;
	Execute[CHECK_NAYAX_UART_BUFFER-1]=ProccessNayaxUARTInBuffer;
	Execute[SEND_4G_COMMAND-1]=Proccess4GModuleCommand;
	Execute[CHECK_4G_UART_BUFFER-1]=Proccess4GModuleUARTInBuffer;
	Execute[SEND_DAM_COMMAND-1]=SendDAMCommand;
	Execute[CHECK_DAM_BUFFER-1]=ProcessDAMInBuffer;
	Execute[SEND_TOUCHSREEN_DATA-1]=SendTouchScreenData;
	Execute[GET_TEMPERTURE_DATA-1]=GetTempertureData;
	Execute[CHECK_PARA_BUFFER-1]=ProcessTouchScreenUARTInBuffer;
	Execute[CHECK_BATT-1]=Detect_BATT;
	Execute[CHECK_LED-1]=ProcessLEDStatus;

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
	SendCoinDataBufferPoint.Head=0;
	SendCoinDataBufferPoint.Tail=0;
	SendCoinDataBufferPoint.QueueLen=0;
	SendCoinDataBufferPoint.Len=SEND_COIN_BUFFER_LENGTH;	

	MemorySet((uint8_t *)&CoinInBuffer,0,IN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&SendCoinDataBuffer,0,SEND_COIN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&ucCoinDataBuffer,0,sizeof(ucCoinDataBuffer));
	MemorySet((uint8_t *)&COIN_CHANNEL,0,sizeof(COIN_CHANNEL));
	
	ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
	ucPulseOutType=PULSE_OUT_NA;
	ucCashType=Type_NA;
	
	ucSendCoinCommandIndex=0;
	ucQueryCoinNoResponseCount=0;
	ucCurrentCoinIndex=0;
	ucCoinOutChannel=0;
	ucCoinOutEnable=FALSE;
	ucRelayOutputStatus=FALSE;
	ui16PulseOutTimerIndex=0xFFFF;

	//============================TELEVEND=========================================
	MemorySet((uint8_t *)&TelevendInBuffer,0,IN_BUFFER_LENGTH);
	MemorySet((uint8_t *)&TelevendOutBuffer,0,OUT_BUFFER_LENGTH);	
	MemorySet((uint8_t *)&TelevendCommandBuffer,0,EVENT_QUEUE_LENGTH);	
	MemorySet((uint8_t *)&TelevendRecordBuffer,0,sizeof(TelevendRecordBuffer));	
	
	//初始化读卡器接收队列
	TelevendInBufferPoint.Head=0;
	TelevendInBufferPoint.Tail=0;
	TelevendInBufferPoint.QueueLen=0;
	TelevendInBufferPoint.Len=IN_BUFFER_LENGTH;
	//初始化读卡器命令队列
	TelevendCommandBufferPoint.Head=0;
	TelevendCommandBufferPoint.Tail=0;
	TelevendCommandBufferPoint.QueueLen=0;
	TelevendCommandBufferPoint.Len=EVENT_QUEUE_LENGTH;

	TelevendRecordBufferPoint.Head=0;
	TelevendRecordBufferPoint.Tail=0;
	TelevendRecordBufferPoint.QueueLen=0;
	TelevendRecordBufferPoint.Len=SEND_COIN_BUFFER_LENGTH;

	MemorySet((uint8_t *)&ucMultiChannelPulses,0,5*10);
	ucMultiPulseDelay=0;
	ucMultiPulseIndex=0;
	ucMultipulseCoinIndex=0;
	
	ui16AdBlueFlowDelayCount=DEFAULT_FLOW_DELAY_COUNT;

	//=======================================falsh==========================================
	GenerateDefalutFlashAndRunConfig();

	//============================PAYTEF=========================================
	ucPaytefCommunicationID=0;
	GetVersionValue();
	ResetPaytefUnit();
	//Set Defalut Layout Price
	ucLayoutBottonCount=4;
	for(j=0;j<sizeof(ui16LayoutPrice);j++) ui16LayoutPrice[j]=100;
	
	//==============================NAYAX=================================
	ResetNayaxUnit();
	ReadNayaxConfig();//nayaxConfig初始化
	
	ucIsToResetParameter=RESET_PARAMETER;
	ucIsChangingLayout=FALSE;
	ui16TouchlessCardValue=DEFAULT_TOUCHLESS_CARD_VALUE;
	ui16CurrentAdBluePulses=0;
	ucCurrentAdBlueLtrIndex=0;
	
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
	Module4GCommandBufferPoint.Len=IN_BUFFER_LENGTH;
	
	ucModule4GCommand=0;
	ucModule4GSubCommand=0;
	ucModule4GCommandIndex=0;
	ucModule4GCommandCount=MODULE4G_COMMAND_DELAY;
	ucModule4GOverTimeCount=5;
	ucModule4GOverTimeIndex=0;
	ucTCPConnectDelayIndex = 0;
	ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
	MemorySet((uint8_t *)&Alarm,0,sizeof(Alarm));
	IsProcessReceive = FALSE;
	IsConnectServer = FALSE;
	processNextSubCommand = TRUE;
	Signal_Strength = 0;
	
	ucTCPConnectDelayIndex = 0;
	ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
	ucTCPReceiveIndex = 0;
	ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;

	//==========================I2C通讯传感器数据=============================================
	MemorySet((uint8_t *)&DAMInBuffer,0,sizeof(DAMInBuffer));
	MemorySet((uint8_t *)&DAMOutBuffer,0,sizeof(DAMOutBuffer));
	
	ReceiveLen = 0; 
	MemorySet((uint8_t *)&SensorData,0,6);
	MemorySet((uint8_t *)&SSensorData,0,6);
	ucDAMCommandWaitIndex = 0;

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
	MemorySet((uint8_t *)TouchScreenRunConfig.SerialNumber,0,sizeof(TouchScreenRunConfig.SerialNumber));
	MemorySet((uint8_t *)TouchScreenRunConfig.Domainaddtion,0,sizeof(TouchScreenRunConfig.Domainaddtion));
	MemorySet((uint8_t *)TouchScreenRunConfig.SeverIp,0,sizeof(TouchScreenRunConfig.SeverIp));
	
	isUpdataConfig = FALSE;
	SendSensorDataIndex = 0;

	//=====================================OTA=============================================
	RemoteUpdataConfig.isJumpFlag = 0;
	RemoteUpdataConfig.JumpAddr = 0;
	
	MemorySet((uint8_t *)OTABuffer,0,sizeof(OTABuffer));
	MemorySet((uint8_t *)RemoteVersion,0,sizeof(RemoteVersion));
	PackageWriteApp = 0;
	RemoteUpdataFlag = FALSE;
	
	PackageId = 0;
	PackageSize = 0;
	PackageSum = 0;
	
	//==================================充电相关参数=======================================
	BattChargeFlag = 0;
	BattChargeIndex = 0;
	BattChargeCount = BATT_CHARGE_TIME;
}

int main(void)
{
	uint8_t head,tail;
	enum EventId eventID;

	if((FMC_READ(OTA_JUMPFLAG_ADDR)) == OTA_JUMPFLAG_VALUE)//检查是否有更新包并已跳转
	{
		switch(FMC_READ(OTA_JUMP_ADDR))//若已跳转则更新中断向量表，并开启中断
		{
			case OTA_APP2_ADDR:
				nvic_vector_table_set(NVIC_VECTTAB_FLASH,OTA_APPJUMP_OFFSET1);
				__set_PRIMASK(0); 
				break;
			case OTA_APP3_ADDR:
				nvic_vector_table_set(NVIC_VECTTAB_FLASH,OTA_APPJUMP_OFFSET2);
				__set_PRIMASK(0); 
				break;
			default:
				break;
		}
	}
	
	nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);
	Init_Fwdgt();
	Master_IO_Init();
	Wk2124Init();
	coin_uartx_init();
	Master_Rtc_Init();
	televend_uartx_init();
	module_4g_uartx_init();
	Temperture_IO_Init();
	touchscreen_uartx_init();
	TIMx_Init();
	InitSoftWare();
	
	fwdgt_counter_reload();
	RequestData(10000);
#ifdef DEBUG_MAIN
	StartBar("BootLoader Running");
#endif
	RemoteUpdataConfig.JumpAddr = FMC_READ(OTA_JUMP_ADDR);
	RemoteUpdataConfig.isJumpFlag = FMC_READ(OTA_JUMPFLAG_ADDR);

	switch(RemoteUpdataConfig.JumpAddr)
	{
		case OTA_APP2_ADDR:
			if(RemoteUpdataConfig.isJumpFlag != OTA_JUMPFLAG_VALUE)
			{
#ifdef DEBUG_MAIN
				printf("Preparing to Jump to App2\r\n");	
#endif				
				Jump_to_APP(OTA_APP2_ADDR);
			}
			else
			{
#ifdef DEBUG_MAIN
				update_ota_page(OTA_APP2_ADDR,FALSE);
				printf("is App2,updata flash\r\n");	
#endif			
			}
			break;
		case OTA_APP3_ADDR:
			if(RemoteUpdataConfig.isJumpFlag != OTA_JUMPFLAG_VALUE)
			{
#ifdef DEBUG_MAIN
				printf("Preparing to Jump to App3\r\n");	
#endif				
				Jump_to_APP(OTA_APP3_ADDR);
			}
			else
			{
#ifdef DEBUG_MAIN
				update_ota_page(OTA_APP3_ADDR,FALSE);
				printf("is App3,updata flash\r\n");	
#endif			
			}
			break;
		default:
#ifdef DEBUG_MAIN
				printf("No New Version\r\n");	
#endif	
			break;
	}
#ifdef DEBUG_MAIN
	EndBar();
#endif
	fwdgt_counter_reload();
	
#ifdef DEBUG_MAIN
	RequestData(15000);
	printf("\r\n");
	StartBar("StartUp");
	printf("CoinSum:%d\tCardSum:%d\r\n",runConfig.CoinSum,runConfig.CardSum);
	printf("IsDebugMode:%d\r\nDeviceType:%d\r\n",runConfig.IsDebugMode,runConfig.DeviceType);
	printf("Module4GContinousConnection:%d\r\nDAMQueryDelaySec:%d\r\n",runConfig.Module4GContinousConnection,runConfig.DAMQueryDelaySec);
	
	RequestData(15000);
	fwdgt_counter_reload();
	printf("SerialNumber:%s\r\n",runConfig.SerialNumber);
	printf("APN:%s\r\n",runConfig.APN);
	printf("SeverIP:%s\r\n",runConfig.SeverIP);
	printf("SeverPort:%s\r\n",runConfig.SeverPort);
	printf("DomainAddtion:%s\r\n",runConfig.DomainAddtion);
	printf("ConnectTime:%02d:%02d:00\r\n",runConfig.ConnectTime[0],runConfig.ConnectTime[1]);
	printf("ConnectCount:%d\r\n",runConfig.ConnectCount);
	printf("Version:%02d.%02d.%02d\r\n",ucVersionValue[0],ucVersionValue[1],ucVersionValue[2]);
	RequestData(15000);
	EndBar();
#endif	

	//上电签到，并上传刷卡器产品信息
	AddDataToQueue(Sever_SignIn,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
	AddDataToQueue(Server_TelevendInfo,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
	IsConnectServer = TRUE;
	ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
	ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
	if(runConfig.Module4GContinousConnection)//若4G模块未启动则启动，已启动等待发送
	{
		ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
	}
	else
	{
		if(ucModule4GCommand == IDLE)
		{
			ucModule4GCommand = QPOW; 
		}
	}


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
					//执行完一个任务进行喂狗操作//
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
