#ifndef __MASTER_VARIABIES_H__
#define __MASTER_VARIABIES_H__

#include <stdint.h>

#define DEBUG_MAIN		

#ifdef DEBUG_MAIN
//#define DEBUG_COIN
#define DEBUG_PAYTEF
//#define DEBUG_PLUSE
//#define DEBUG_MODULE4G
//#define DEBUG_OTA
//#define DEBUG_SCREEN
//#define DEBUG_SENSOR
#endif

#define MCI2_MasterMCU_Version  "10.02.00_APP2"
//#define MCI2_MasterMCU_Version  "10.02.00_APP3"

#define FALSE 0
#define TRUE 1

#define IN_BUFFER_LENGTH 	512		//接收缓存长度
#define OUT_BUFFER_LENGTH 256			//发送缓存长度
#define EVENT_QUEUE_LENGTH 32			//事件队列长度

#define PULSE_OUT_TIMER_COUNT	6  //投币机脉冲延时时间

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
	SEND_4G_COMMAND,
	CHECK_4G_UART_BUFFER,
	SEND_DAM_COMMAND,
	CHECK_DAM_BUFFER,
	SEND_TOUCHSREEN_DATA,
	GET_TEMPERTURE_DATA,
	CHECK_PARA_BUFFER,
	CHECK_BATT,
	EVENTID
};
enum CoinValidatorStatus
{
	INITIALIZE_COIN_VALIDATOR=0,
	QUERY_COIN_VALIDATOR=1,
	DISABLE_COIN_VALIDATOR=2,
	CARD_VALUE_COIN_VALIDATOR=3,
	UNKNOW_COIN_STATUS=4
};
enum PulseOutType
{
	PULSE_OUT_NA,
	PULSE_OUT_COIN,
	PULSE_OUT_CARD
};
enum CoinType
{
	Type_NA,
	TOKEN,
	EU,
	GB,
};
extern uint8_t EventQueue[EVENT_QUEUE_LENGTH];				//事件队列
extern typQueuePoint EventQueuePoint;//事件队列

extern uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存
extern uint8_t ucCoinDataBuffer[16];
extern uint8_t SendCoinDataBuffer[32];
extern uint8_t SendCoinTypeBuffer[32];

extern typQueuePoint CoinInBufferPoint;//投币机队列
extern typQueuePoint SendCoinDataBufferPoint;

extern enum CoinValidatorStatus ucCoinValidatorStatus;//投币机状态
extern enum PulseOutType ucPulseOutType;//脉冲类型
extern enum CoinType ucCoinType;

extern const uint8_t ucEnableCoinChannel[7];//mci使能投币机
extern const uint8_t ucDisableCoinChannel[7];//mci失能投币机
extern const uint8_t ucPollingCredit[5];//mci查询
extern const uint8_t ucDefaultCoinBytes[16];//投币机查询回复
extern const uint8_t ucDefaultCoinChannelReply[5];//投币机使能/失能回复

extern uint8_t ucSendCoinCommandIndex;//投币命令发送等待
extern uint8_t ucQueryCoinNoResponseCount;
extern uint8_t ucCurrentCoinIndex;
extern uint8_t ucCoinOutChannel;
extern uint8_t ucCoinOutEnable;
extern uint8_t ucRelayOutputStatus;
extern uint16_t ui16PulseOutTimerCount;
extern uint16_t ui16PulseOutTimerIndex;

//=============================读卡器==================================
//发送命令延时时间5*100ms
#define TELEVEND_CMD_DELAY						5
//脉冲发送间隔3s
#define MULTI_PULSE_INTERVAL_COUNT 		64*3
//默认流量延时次数
#define DEFAULT_FLOW_DELAY_COUNT			250

typedef struct 
{	
	uint8_t PassWord[8];

	uint16_t CoinSum;
	uint16_t CardSum;
	
	uint16_t ucIsDebugMode;
	uint16_t DAMQueryDelaySec;
	uint16_t DeviceType;
	uint16_t Module4GContinousConnection;
	
	uint8_t SerialNumber[21];
	uint8_t SeverIP[16];								
	uint8_t SeverPort[6];	
	uint8_t DomainAddtion[32];	
	uint8_t ConnectTime[3];
	uint8_t ConnectCount;
	
	uint8_t APN[20];//M-7.23
}typRunConfig;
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
	Event_Botton	=0x01
};

extern uint8_t PaytefInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
extern uint8_t PaytefOutBuffer[OUT_BUFFER_LENGTH];		//读卡器发送缓存
extern uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];

extern typQueuePoint PaytefInBufferPoint;
extern typQueuePoint PaytefCommandBufferPoint;
extern typRunConfig runConfig;

extern enum PaytefStatus ucPaytefWaitLabel;
extern enum PaytedEvent PaytefEventCode;

extern uint8_t ucPaytefResponseBytesCount;
extern uint8_t ucPaytefCommandWaitIndex;
extern uint8_t uiPaytefCommunicationID;
extern uint8_t ucBottonID;
extern uint8_t ucBottonPluse;
extern uint8_t ucMultiPulseDelay;
extern uint8_t ucMultiChannelPulses[10][5];
extern uint8_t ucMultiPulseIndex;
extern uint8_t ucMultipulseCoinIndex;
//extern uint8_t ucMultipluseCount;
extern uint8_t ucVersionValue[3];

extern uint16_t ui16TCROverTimeCount;
extern uint16_t ui16TCROverTimeIndex;
extern uint16_t ui16BottonPrice;
extern uint16_t ui16StartToWaitPulse;
extern uint16_t ui16AdBlueFlowDelayCount;


extern const uint8_t ucCoinTypeValues[];
extern const uint8_t ucCoinTypeValueChannel[];
extern const uint8_t ucDefaultCommandBytes[14];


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
extern uint8_t SIMOperator[10];
extern uint8_t ucSIMOperatorLen;
extern uint8_t Alarm[7];
extern uint8_t IsConnectServer;
extern uint8_t IsProcessReceive;
extern uint8_t processNextSubCommand;

extern uint8_t Signal_Strength;//M-7.25

extern uint16_t ucTCPConnectDelayIndex;
extern uint16_t ucTCPConnectDelayCount;
extern uint16_t ucTCPReceiveIndex;
extern uint16_t ucTCPReceiveCount;

extern uint8_t ucDefaultConnectTime[8];
extern uint8_t ucDefaultSerialNumber[20];
extern uint8_t ucDefaultDomainAddtion[32];
extern uint8_t ucDefaultAPN[20];
extern uint8_t ucDefaultServerIP[16];
extern uint8_t ucDefaultServerPort[6];
extern uint8_t ucDefaultKeepAlive[16];

//============================I2C通讯传感器数据=============================================
#define DAM_CMD_DELAY 4*60  //*250ms

extern uint8_t DAMInBuffer[IN_BUFFER_LENGTH];		//SPI通讯接收传感器数据接收缓存
extern uint8_t DAMOutBuffer[OUT_BUFFER_LENGTH];

extern uint16_t ucDAMCommandWaitIndex;
extern uint16_t ucDAMCommandWaitCount;
//extern uint8_t ucQuerySlaveNoResponseCount;

extern int16_t SensorData[6];
extern float SSensorData[6];
extern uint8_t ReceiveLen;

//===================================RTC数据============================================
extern uint8_t CurrentTime[8];

//==================================触摸屏数据==========================================
#define FLASH_FRAME_VALUE 0xABAA
#define PASSWORD_DELAY 4*2//2s
#define PASSWORD_ERR_DELAY 4*10//5s
#define PASSWORD_COUNT 2
#define PASSWORD_OVERTIMR 4*30//30s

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
	
	uint8_t PassWord[8];
	uint8_t Reserv;
}TouchScreenTyp;

enum DeviceTyp
{
	NAYAX = 1,
	PAYTEF,
};

typedef struct
{
	uint16_t	FlashFrame;
	
	uint8_t PassWord[8];
	
	uint16_t CoinSum;
	uint16_t CardSum;
	
	uint16_t ucIsDebugMode;
	uint16_t DAMQueryDelaySec;
	uint16_t DeviceType;
	uint16_t Module4GContinousConnection;
	
	uint8_t SerialNumber[20];
	uint8_t SeverIP[16];								
	uint8_t SeverPort[6];	
	uint8_t DomainAddtion[32];	
	uint8_t ConnectTime[3];
	uint8_t ConnectCount;
	
	//M-7.23
	uint8_t APN[20];
}FlashConfigTyp;

extern uint8_t TouchScreenOutBuffer[OUT_BUFFER_LENGTH];
extern uint8_t TouchScreenInBuffer[IN_BUFFER_LENGTH];


extern typQueuePoint TouchScreenInBufferPoint;
extern TouchScreenTyp TouchScreenRunConfig;
extern FlashConfigTyp FlashConfig;

extern uint16_t SendSensorDataIndex;
extern uint8_t isPassWordMode;
extern uint8_t PassWordCount;
extern uint16_t PassWordDelayIndex;
extern uint8_t isEnterPassWordScreen;
extern uint16_t EnterPassWordDelayIndex;
extern uint8_t isPassWordERR;
extern uint16_t PassWordERRDelayIndex;

extern uint8_t isUpdataConfig;


extern uint8_t ucDefaultPassWord[8];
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
