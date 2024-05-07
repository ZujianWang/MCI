#ifndef __MASTER_VARIABIES_H__
#define __MASTER_VARIABIES_H__

#include <stdint.h>
#define DEBUG

#ifdef DEBUG
#define DEBUG_MAIN
//#define DEBUG_COIN
//#define DEBUG_PAYTEF
//#define DEBUG_DAM
//#define DEBUG_PLUSE
#define DEBUG_MODULE4G
#endif

#define FALSE 0
#define TRUE 1


#define IN_BUFFER_LENGTH 	1024		//接收缓存长度
#define OUT_BUFFER_LENGTH 256			//发送缓存长度
#define EVENT_QUEUE_LENGTH 16			//事件队列长度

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
extern uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存
extern uint8_t PaytefInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
extern uint8_t PaytefOutBuffer[OUT_BUFFER_LENGTH];		//读卡器发送缓存

extern enum CoinValidatorStatus ucCoinValidatorStatus;//投币机状态
extern enum PulseOutType ucPulseOutType;//脉冲类型

extern typQueuePoint EventQueuePoint;//事件队列
extern typQueuePoint CoinInBufferPoint;//投币机队列
extern typQueuePoint ucCoinDataBufferPoint;

extern const uint8_t ucEnableCoinChannel[7];//mci使能投币机
extern const uint8_t ucDisableCoinChannel[7];//mci失能投币机
extern const uint8_t ucPollingCredit[5];//mci查询
extern const uint8_t ucDefaultCoinBytes[16];//投币机查询回复
extern const uint8_t ucDefaultCoinChannelReply[5];//投币机使能/失能回复

extern uint8_t ucSendCoinCommandIndex;//投币命令发送等待
extern uint8_t ucQueryCoinNoResponseCount;
extern uint8_t ucCoinDataBuffer[16];
extern uint8_t ucCurrentCoinIndex;
extern uint8_t ucCoinOutChannel;
extern uint8_t ucCoinOutEnable;
extern uint8_t ucRelayOutputStatus;
extern uint16_t ui16PulseOutTimerCount;
extern uint16_t ui16PulseOutTimerIndex;

//读卡器
//发送命令延时时间5*100ms
#define TELEVEND_CMD_DELAY						5
//脉冲发送间隔3s
#define MULTI_PULSE_INTERVAL_COUNT 		64*3
//默认流量延时次数
#define DEFAULT_FLOW_DELAY_COUNT			300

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
typedef struct 
{
	uint16_t 	ui16AdBlueFlowDelayCount;
	
}typRunConfig;



extern uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];

extern enum PaytefStatus ucPaytefWaitLabel;
extern enum PaytedEvent PaytefEventCode;

extern typQueuePoint PaytefInBufferPoint;
extern typQueuePoint PaytefCommandBufferPoint;

extern typRunConfig runConfig;

extern uint8_t ucPaytefResponseBytesCount;
extern uint8_t ucNayaxCommandWaitIndex;
extern uint8_t ui16PaytefCommunicationID;
extern uint8_t ucBottonID;
extern uint8_t ucBottonPluse;
extern uint8_t ucMultiPulseDelay;
extern uint8_t ucMultiChannelPulses[10][5];
extern uint8_t ucMultiPulseIndex;
extern uint8_t ucMultipulseCoinIndex;
//extern uint8_t ucMultipluseCount;

extern uint16_t ui16TCROverTimeCount;
extern uint16_t ui16TCROverTimeIndex;
extern uint16_t ui16BottonPrice;
extern uint16_t ui16StartToWaitPulse;

extern const uint8_t ucCoinTypeValues[];
extern const uint8_t ucCoinTypeValueChannel[];
extern const uint8_t ucDefaultCommandBytes[14];


//4G模块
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
typedef struct
{
	uint8_t SeralNumber[16];
	uint8_t SIMOperator[10];
	uint8_t SeverIP[16];								
	uint8_t SeverPort[6];														
}Module4GConfigTyp;

extern uint8_t ucDefaultSerialNumber[16];
extern uint8_t ucDefaultServerIP[16];
extern uint8_t ucDefaultServerPort[6];
extern uint8_t ucDefaultKeepAlive[12];


extern uint8_t Module4GInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存
extern uint8_t Module4GOutBuffer[OUT_BUFFER_LENGTH];

extern typQueuePoint Module4GInBufferPoint;
extern Module4GConfigTyp Module4GConfig;

extern uint8_t ucModule4GCommand;
extern uint8_t ucModule4GSubCommand;
extern uint8_t ucModule4GCommandCounter;
extern uint8_t ucModule4GCommandIndex;
extern uint8_t ucModule4GOverTimeCount;
extern uint8_t ucModule4GOverTimeIndex;
extern uint8_t ucSIMOperatorLen;
extern uint8_t ucServerIPLen;
extern uint8_t ucServerPortLen;


//传感器数据
extern uint8_t DAMInBuffer[IN_BUFFER_LENGTH];		//SPI通讯接收传感器数据接收缓存
extern uint8_t DAMOutBuffer[OUT_BUFFER_LENGTH];

extern typQueuePoint DAMInBufferPoint;

extern uint8_t ucQuerySlaveNoResponseCount;

extern uint16_t SensorData[6][2];


//参数设置数据
extern uint8_t ParameterInBuffer[IN_BUFFER_LENGTH];		
extern uint8_t ParameterOutBuffer[OUT_BUFFER_LENGTH];

extern typQueuePoint ParameterInBufferPoint;

extern uint8_t ucParameterNoResponseCount;            



//=====================================//
/*Slave MCU Variables*/
extern uint8_t SlaveInBuffer[IN_BUFFER_LENGTH];
extern uint8_t SlaveOutBuffer[OUT_BUFFER_LENGTH];


extern typQueuePoint SlaveInBufferPoint;

extern uint8_t IsGroup1Ready;
extern uint8_t WaterPressureSensor_Group1;
extern uint8_t AirPressureSensor_Group1;
extern uint8_t SuctionSensor_Group1;
extern uint8_t WaterPressureSensor_Group2;
extern uint8_t AirPressureSensor_Group2;
extern uint8_t SuctionSensor_Group2;

extern uint8_t ucPrintDebugFlag;
extern uint8_t ucProcessSPIDataFlag;
extern uint8_t ucQueryDAMFlag;







//=====================================//




#endif /*__MASTER_VARIABIES_H__ */
