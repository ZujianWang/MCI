#include "variables.h"

uint8_t EventQueue[EVENT_QUEUE_LENGTH];				//事件队列
uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存

enum CoinValidatorStatus ucCoinValidatorStatus;//投币机状态
enum PulseOutType ucPulseOutType;

typQueuePoint EventQueuePoint;//事件队列
typQueuePoint CoinInBufferPoint;//投币机队列
typQueuePoint ucCoinDataBufferPoint;

const uint8_t ucEnableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0xff,0xff,0x16};//mci使能投币机
const uint8_t ucDisableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0x00,0x00,0x14};//mci失能投币机
const uint8_t ucPollingCredit[5] = {0x02,0x00,0x01,0xE5,0x18};//mci查询
const uint8_t ucDefaultCoinBytes[16]={0x01,0x0B,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xF2};//投币机查询回复
const uint8_t ucDefaultCoinChannelReply[5] = {0x01,0x00,0x02,0x00,0xFD};//投币机使能/失能回复

uint8_t ucSendCoinCommandIndex;
uint8_t ucQueryCoinNoResponseCount;
uint8_t ucCoinDataBuffer[16];
uint8_t ucCurrentCoinIndex;
uint8_t ucCoinOutChannel;
uint8_t ucCoinOutEnable;
uint8_t ucRelayOutputStatus;
uint16_t ui16PulseOutTimerCount;
uint16_t ui16PulseOutTimerIndex;

//uint8_t PaytefInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
//uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];//读卡器命令缓冲

