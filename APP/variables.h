#ifndef __MASTER_VARIABIES_H__
#define __MASTER_VARIABIES_H__

#include <stdint.h>

#define DEBUG_MAIN		

#ifdef DEBUG_MAIN
#define DEBUG_COIN
//#define DEBUG_PLUSE
//#define DEBUG_TELEVEND
//#define DEBUG_MODULE4G
//#define DEBUG_OTA
//#define DEBUG_SCREEN
//#define DEBUG_PARA
#endif


#define MCI2_MasterMCU_Version  "10.02.03_APP1"

#define FALSE 0
#define TRUE 1

#define BARLEN 50


#define IN_BUFFER_LENGTH 	512		//接收缓存长度
#define OUT_BUFFER_LENGTH 256			//发送缓存长度
#define EVENT_QUEUE_LENGTH 32			//事件队列长度

typedef struct
{
	uint16_t Head;								//环形缓冲头指针
	uint16_t Tail;								//环形缓冲尾指针    
	uint16_t QueueLen;						//环形缓冲队列长度
	uint16_t Len;									//环形缓冲长度
}typQueuePoint;

//事件ID
enum EventId
{
	SEND_COIN_COMMAND=1,
	CHECK_COIN_UART_BUFFER=2,
	SEND_PAYTEF_COMMAND,
	CHECK_PAYTEF_UART_BUFFER,
	SEND_NAYAX_COMMAND,
	CHECK_NAYAX_UART_BUFFER,
	SEND_4G_COMMAND,
	CHECK_4G_UART_BUFFER,
	SEND_DAM_COMMAND,
	CHECK_DAM_BUFFER,
	SEND_TOUCHSREEN_DATA,
	GET_TEMPERTURE_DATA,
	CHECK_PARA_BUFFER,
	CHECK_BATT,
	CHECK_LED,
	EVENTID
};
enum PulseOutType
{
	PULSE_OUT_NA,
	PULSE_OUT_COIN,
	PULSE_OUT_CARD
};

extern uint8_t EventQueue[EVENT_QUEUE_LENGTH];				//事件队列
extern typQueuePoint EventQueuePoint;//事件队列

	//============================COIN=========================================
#define PULSE_OUT_TIMER_COUNT	6  //投币脉冲延时时间
#define SEND_COIN_BUFFER_LENGTH 32

enum CoinValidatorStatus
{
	INITIALIZE_COIN_VALIDATOR=0,
	QUERY_COIN_VALIDATOR=1,
	DISABLE_COIN_VALIDATOR=2,
	CARD_VALUE_COIN_VALIDATOR=3,
	UNKNOW_COIN_STATUS=4
};
enum CashType
{
	Type_NA,
	Product1,
	Product2,
	Product3,
	Product4,
	TOKEN,
	EU,
	GB,
	Product5,
	Product6,
};

extern uint8_t CoinInBuffer[IN_BUFFER_LENGTH];
extern uint8_t SendCoinDataBuffer[SEND_COIN_BUFFER_LENGTH];
extern uint8_t ucCoinDataBuffer[16];
extern uint8_t COIN_CHANNEL[6];

extern typQueuePoint CoinInBufferPoint;
extern typQueuePoint SendCoinDataBufferPoint;

extern enum CoinValidatorStatus ucCoinValidatorStatus;
extern enum PulseOutType ucPulseOutType;
extern enum CashType ucCashType;

extern uint8_t ucSendCoinCommandIndex;//投币命令发送等待
extern uint8_t ucQueryCoinNoResponseCount;
extern uint8_t ucCurrentCoinIndex;
extern uint8_t ucCoinOutChannel;
extern uint8_t ucCoinOutEnable;
extern uint8_t ucRelayOutputStatus;
extern uint16_t ui16PulseOutTimerIndex;

	//============================Flash=========================================
#define FLASH_FRAME_VALUE 0xABAC

typedef struct 
{	
	uint16_t FlashFrame;
	uint16_t CoinSum;
	uint16_t CardSum;
	
	uint16_t IsDebugMode;
	uint16_t DeviceType;
	uint16_t Module4GContinousConnection;
	uint16_t DAMQueryDelaySec;
	
	uint8_t SerialNumber[21];//实际使用长度20
	uint8_t SeverIP[20];		//实际使用长度16
	uint8_t SeverPort[8];	//实际使用长度6
	uint8_t APN[20];//M-7.23
	uint8_t DomainAddtion[32];	
	uint8_t ConnectTime[3];
	uint8_t ConnectCount;
}typSystemConfig;	

extern typSystemConfig runConfig;
extern typSystemConfig FlashConfig;

	//============================TELEVEND=========================================
//默认流量延时时间*100ms
#define DEFAULT_FLOW_DELAY_COUNT			300	
	
extern uint8_t TelevendInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
extern uint8_t TelevendOutBuffer[OUT_BUFFER_LENGTH];		//读卡器发送缓存
extern uint8_t TelevendCommandBuffer[EVENT_QUEUE_LENGTH];

extern uint8_t TelevendRecordBuffer[2][SEND_COIN_BUFFER_LENGTH];

extern typQueuePoint TelevendInBufferPoint;
extern typQueuePoint TelevendCommandBufferPoint;
extern typQueuePoint TelevendRecordBufferPoint;

extern uint8_t ucTelevendCommandWaitIndex;
extern uint8_t ucMultiPulseDelay;
extern uint8_t ucMultiChannelPulses[10][5];
extern uint8_t ucMultiPulseIndex;
extern uint8_t ucMultipulseCoinIndex;

extern uint16_t ui16AdBlueFlowDelayCount;
extern uint16_t ui16TCROverTimeCount;
extern uint16_t ui16TCROverTimeIndex;

	//============================PAYTEF=========================================
//发送命令延时时间5*100ms
#define TELEVEND_CMD_DELAY						5
//脉冲发送间隔3s
#define MULTI_PULSE_INTERVAL_COUNT 		64*3

enum PaytefStatus
{
	TELEVEND_CMD_IDLE		=0x00,
	TELEVEND_CMD_RESET	=0x01,
	TELEVEND_CMD_INFO		=0x02,
	TELEVEND_CMD_TIME		=0x03,
	TELEVEND_CMD_ENABLE	=0x04,
	TELEVEND_CMD_KEEP_ALIVE=0x05,
	TELEVEND_CMD_END_SESSION,
	TELEVEND_CMD_SEND_COIN_DATA,
};
enum PaytedEvent
{
	Event_IDLE		=0x00,
	Event_Botton	=0x01,
	Event_Info = 0x02,
};

extern enum PaytefStatus ucPaytefWaitLabel;
extern enum PaytedEvent PaytefEventCode;

extern uint8_t ucVersionValue[3];
extern uint8_t ucPaytefCommunicationID;
extern uint8_t ucPaytefResponseBytesCount;
extern uint8_t ucBottonID;
extern uint8_t ucBottonPluse;
extern uint8_t ucLayoutBottonCount;

extern uint16_t ui16BottonPrice;
extern uint16_t ui16StartToWaitPulse;
extern uint16_t ui16LayoutPrice[8];



extern const uint8_t ucCoinTypeValues[];
extern const uint8_t ucCoinTypeValueChannel[];
extern const uint16_t u16CoinTypeValues[];
//==============================NAYAX=================================
#define PARAMETER_INI_FLAG	0xA55A
#define RESET_PARAMETER			FALSE
//在100ms定时器10*100=1s
#define NAYAX_ALIVE_DELAY				10

typedef struct														
{
	uint32_t NayaxConfigFrame;
	uint16_t Price[6];//0-最小金额,4-最大金额
	uint8_t ucIsVPOS;
	uint8_t ucLayoutID;
	uint8_t ucButtonCount;
	uint8_t ucLayoutTitle[26];//第一个字节为长度标识
	uint8_t ucLayoutZoneText[6][3][12];//Max=6*3*12=216
	uint8_t ucButtonID[8];
}typNayaxConfig;
extern typNayaxConfig nayaxConfig;

extern uint8_t ucNayaxWaitLabel;
extern uint8_t ucNayaxResponseBytesCount;
extern uint8_t  ucIsFoundReset;
extern uint8_t ucNayaxDeviceSourceHigh;
extern uint8_t ucNayaxDeviceSourceLow;
extern uint8_t ucNayaxAmitSourceHigh;
extern uint8_t ucNayaxAmitSourceLow;
extern uint8_t ucNayaxResponseID;
extern uint8_t ucResponseFunctionCode;
extern uint8_t ucResponseMDBCode;
extern uint8_t ucNayaxCommunicationID;

extern uint8_t ucIsToResetParameter;
extern uint8_t ucIsSendPriceMessage;
extern uint8_t ucIsChangingLayout;
extern uint8_t ucCurrentAdBlueLtrIndex;
extern uint8_t ucNayaxSendCoinStatus;
extern uint8_t ucCoinNayaxID;
extern uint8_t ucNayaxCoinInterval;
extern uint8_t ucNayaxAfterCoinDelay;

extern uint8_t NayaxBottonID;

extern uint16_t ui16TouchlessCardValue;
extern uint16_t ui16CurrentAdBluePulses;

//===========================4G模块===================================
#define MODULE4G_COMMAND_DELAY		8		//*200ms    	1.6s
#define MODULE4G_TCP_CONNECT_DELAY 5*4  //*200ms    4s
#define MODULE4G_TCP_REVEIVE_DELAY 5*3  //*200ms    3s
#define MODULE4G_TCP_KEEPALIVE_DELAY 5*60*5  //*200ms    60s*5=5min

enum Event4GModule
{
	IDLE=0,
	QPOW,
	AT,
	ATE0,
	CPIN,
	CSQ,
	QCCID,
	QIDEACT,
	QICSGP,
	QIACT,
	QIACT2,
	CREG,
	CGREG,
	QIOPEN,
	QISEND,
	QICLOSE,
//	CGDCONT,
};
enum EventSever
{
	Sever_KeepAlive=0,
	Sever_SignIn,
	Sever_UploadSensorData,
	Sever_Alarm,
	Server_Remote_Begin,
	Server_Remote_Updata,
	Server_Remote_End,
	Server_TelevendInfo,
	Server_SendCoin,
	Server_SendCard,
};

extern uint8_t Module4GInBuffer[IN_BUFFER_LENGTH];				//4G接收缓存
extern uint8_t Module4GOutBuffer[OUT_BUFFER_LENGTH];
extern uint8_t Module4GCommandBuffer[IN_BUFFER_LENGTH];

extern typQueuePoint Module4GInBufferPoint;
extern typQueuePoint Module4GCommandBufferPoint;

extern uint8_t ucModule4GCommand;
extern uint8_t ucModule4GSubCommand;
extern uint8_t ucModule4GCommandCount;
extern uint8_t ucModule4GCommandIndex;
extern uint8_t ucModule4GOverTimeCount;
extern uint8_t ucModule4GOverTimeIndex;
extern uint8_t Alarm[7];
extern uint8_t IsConnectServer;
extern uint8_t IsProcessReceive;
extern uint8_t processNextSubCommand;
extern uint8_t Signal_Strength;//M-7.25

extern uint16_t ucTCPConnectDelayIndex;
extern uint16_t ucTCPConnectDelayCount;
extern uint16_t ucTCPReceiveIndex;
extern uint16_t ucTCPReceiveCount;

extern const uint8_t ucDefaultConnectTime[10];
extern const uint8_t ucDefaultSerialNumber[20];
extern const uint8_t ucDefaultDomainAddtion[32];
extern const uint8_t ucDefaultAPN[20];
extern const uint8_t ucDefaultServerIP[16];
extern const uint8_t ucDefaultServerPort[6];
extern const uint8_t ucDefaultKeepAlive[16];

//============================I2C通讯传感器数据=============================================
#define DAM_CMD_DELAY 3  //*250ms

extern uint8_t DAMInBuffer[IN_BUFFER_LENGTH];		//SPI通讯接收传感器数据接收缓存
extern uint8_t DAMOutBuffer[OUT_BUFFER_LENGTH];

extern uint8_t ReceiveLen;
extern float SSensorData[6];
extern int16_t SensorData[6];
extern uint16_t ucDAMCommandWaitIndex;

//===================================RTC数据============================================
extern uint8_t CurrentTime[8];

//==================================触摸屏数据==========================================
typedef struct
{
	uint8_t IsDebugMod[4];
	uint8_t DeviceType[6];
	uint8_t Module4GContinnousConnect[4];
	uint16_t DAMConnectTime;
	
	uint16_t ServerPort;
	uint16_t ConnectHour;
	uint16_t ConnectMinute;
	uint16_t ConnectSec;
	uint16_t ConnectCount;
	uint8_t SerialNumber[20];
	uint8_t Domainaddtion[32];
	uint8_t SeverIp[16];	
	uint8_t Reserv;
}TouchScreenTyp;

enum DeviceTyp
{
	NAYAX = 1,
	PAYTEF,
};

extern uint8_t TouchScreenOutBuffer[OUT_BUFFER_LENGTH];
extern uint8_t TouchScreenInBuffer[IN_BUFFER_LENGTH];

extern typQueuePoint TouchScreenInBufferPoint;
extern TouchScreenTyp TouchScreenRunConfig;

extern uint8_t isUpdataConfig;
extern uint16_t SendSensorDataIndex;

extern uint8_t ucDefaultReturnMainScreen[8];

//=======================================OTA========================================
#define OTA_BUFFER_LENGTH	1024

typedef struct
{
	uint32_t JumpAddr;
	uint32_t isJumpFlag;
}RemoteUpdataTyp;

extern RemoteUpdataTyp RemoteUpdataConfig;

extern uint8_t OTABuffer[OTA_BUFFER_LENGTH];

extern uint8_t RemoteVersion[3];
extern uint8_t PackageWriteApp;
extern uint8_t RemoteUpdataFlag;

extern uint16_t PackageId;
extern uint16_t PackageSize;
extern uint16_t PackageSum;

//============================================BATT=================================================
#define BATT_CHARGE_TIME 	5*60*60 //30min

extern uint8_t BattChargeFlag;
extern uint16_t BattChargeIndex;
extern uint16_t BattChargeCount;



#endif /*__MASTER_VARIABIES_H__ */
