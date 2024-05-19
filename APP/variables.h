#ifndef __MASTER_VARIABIES_H__
#define __MASTER_VARIABIES_H__

#include <stdint.h>

#define DEBUG_MAIN		

#ifdef DEBUG_MAIN
//#define DEBUG_COIN		
//#define DEBUG_PAYTEF
//#define DEBUG_PLUSE
//#define DEBUG_MODULE4G
#define DEBUG_PARAMETER
//#define DEBUG_DAM
#endif

//#define Version_1_Value         0x00
//#define Version_2_Value         0x00
//#define Version_3_Value         0x01

#define MCI2_MasterMCU_Version  "00.00.02"

#define FALSE 0
#define TRUE 1

#define IN_BUFFER_LENGTH 	1024		//接收缓存长度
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
	CHECK_PARA_SPI_BUFFER,
	SEND_DAM_COMMAND,
	CHECK_DAM_BUFFER,
	SEND_TOUCHSREEN_DATA,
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
extern uint8_t EventQueue[EVENT_QUEUE_LENGTH];				//事件队列
extern typQueuePoint EventQueuePoint;//事件队列

extern uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存
extern uint8_t ucCoinDataBuffer[16];

extern typQueuePoint CoinInBufferPoint;//投币机队列
extern typQueuePoint ucCoinDataBufferPoint;

extern enum CoinValidatorStatus ucCoinValidatorStatus;//投币机状态
extern enum PulseOutType ucPulseOutType;//脉冲类型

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
#define DEFAULT_FLOW_DELAY_COUNT			300

typedef struct 
{	
	uint16_t ucIsDebugMode;
	uint16_t AdblueFlowDelaySecond;
	uint16_t DAMQueryDelayMinute;
//	uint16_t TCPConnectDelaySecond;

	uint8_t SeralNumber[16];
	uint8_t SeverIP[16];								
	uint8_t SeverPort[6];	
	uint8_t ConnectTime[3];
	
}typRunConfig;
enum PaytefStatus
{
	TELEVEND_CMD_IDLE		=0x00,
	TELEVEND_CMD_RESET	=0x01,
	TELEVEND_CMD_INFO		=0x02,
	TELEVEND_CMD_TIME		=0x03,
	TELEVEND_CMD_ENABLE	=0x04,
	TELEVEND_CMD_KEEP_ALIVE=0x05,
	TELEVEND_CMD_END_SESSION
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
#define MODULE4G_COMMAND_DELAY		4*10		//*250ms
#define MODULE4G_TCP_CONNECT_DELAY 10*2  //*100ms

enum Event4GModule
{
	IDLE=0,
	QPOWD=1,
	AT,
	ATE0,
	CPIN,
	CREG,
	CGREG,
	CGDCONT,
	QICSGP,
	QIACT,
	QIACT2,
	QIOPEN,
	QISEND,
	QICLOSE
};
enum EventSever
{
	Sever_SignIn=0,
	Sever_UploadSensorData,
	Sever_Alarm,
	Sever_KeepAlive,
};

extern uint8_t Module4GInBuffer[IN_BUFFER_LENGTH];				//4G接收缓存
extern uint8_t Module4GOutBuffer[OUT_BUFFER_LENGTH];

extern typQueuePoint Module4GInBufferPoint;

extern uint8_t ucModule4GCommand;
extern uint8_t ucModule4GSubCommand;
extern uint8_t ucModule4GCommandCount;
extern uint8_t ucModule4GCommandIndex;
extern uint8_t ucModule4GOverTimeCount;
extern uint8_t ucModule4GOverTimeIndex;
extern uint8_t SIMOperator[10];
extern uint8_t ucSIMOperatorLen;

extern uint16_t ucTCPConnectDelayIndex;
extern uint16_t ucTCPConnectDelayCount;

extern uint8_t ucDefaultConnectTime[8];
extern uint8_t ucDefaultSerialNumber[16];
extern uint8_t ucDefaultServerIP[16];
extern uint8_t ucDefaultServerPort[6];
extern uint8_t ucDefaultKeepAlive[16];

//============================I2C通讯传感器数据=============================================
#define DAM_CMD_DELAY 4*60*10  //*250ms

extern uint8_t DAMInBuffer[IN_BUFFER_LENGTH];		//SPI通讯接收传感器数据接收缓存
extern uint8_t DAMOutBuffer[OUT_BUFFER_LENGTH];

extern uint16_t ucDAMCommandWaitIndex;
extern uint16_t ucDAMCommandWaitCount;
extern uint8_t ucQuerySlaveNoResponseCount;

extern int16_t SensorData[6][2];
extern float SSensorData[3];

//==============================参数设置数据=====================================================
typedef struct
{
	uint16_t ucIsDebugMode;
	uint16_t AdblueFlowDelaySecond;
	uint16_t DAMQueryDelayMinute;
	
	uint8_t SeralNumber[16];
	uint8_t SeverIP[16];								
	uint8_t SeverPort[6];	
	uint8_t ConnectTime[3];
}FlashConfigTyp;

extern uint8_t ParameterInBuffer[IN_BUFFER_LENGTH];		
extern uint8_t ParameterOutBuffer[OUT_BUFFER_LENGTH];

extern FlashConfigTyp FlashConfig;

extern uint8_t ucIsParameterMode;
extern uint8_t ucParameterDataLen;
extern uint8_t ucParameterNoResponseCount;            


//===================================RTC数据============================================
extern uint8_t CurrentTime[8];

//============================================触摸屏数据=================================================
extern uint8_t TouchScreenOutBuffer[OUT_BUFFER_LENGTH];

#endif /*__MASTER_VARIABIES_H__ */
