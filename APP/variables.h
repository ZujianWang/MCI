#ifndef __VARIABIES_H__
#define __VARIABIES_H__

#include <stdint.h>

#define DEBUG
//#define COIN_DEBUG
#define PAYTEF_DEBUG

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
#define TELEVEND_CMD_DELAY				5
enum PaytefStatus
{
	TELEVEND_CMD_IDLE		=0x00,
	TELEVEND_CMD_RESET	=0x01,
	TELEVEND_CMD_INFO		=0x02,
	TELEVEND_CMD_TIME		=0x03,
	TELEVEND_CMD_ENABLE	=0x04,
	TELEVEND_CMD_KEEP_ALIVE=0x05,
	TELEVEND_CMD_EVENT_ACK
};
enum PaytedEvent
{
	Event_IDLE		=0x00,
	Event_Botton	=0x01
};




extern uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];

extern enum PaytefStatus ucNayaxWaitLabel;
extern enum PaytedEvent PaytefEventCode;

extern typQueuePoint PaytefInBufferPoint;
extern typQueuePoint PaytefCommandBufferPoint;

extern uint8_t ucNayaxResponseBytesCount;
extern uint8_t ucNayaxCommandWaitIndex;
extern uint8_t ui16PaytefCommunicationID;
extern uint8_t ucBottonID;
extern uint16_t ui16TCROverTimeCount;
extern uint16_t ui16TCROverTimeIndex;


extern const uint8_t ucDefaultCommandBytes[14];
#endif /*__VARIABIES_H__ */
