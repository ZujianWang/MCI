#include "variables.h"

uint8_t EventQueue[EVENT_QUEUE_LENGTH];//事件队列
uint8_t CoinInBuffer[IN_BUFFER_LENGTH];//投币机接收缓存
uint8_t CoinOutBuffer[OUT_BUFFER_LENGTH];//投币机发送缓存

enum CoinValidatorStatus ucCoinValidatorStatus;//投币机状态
enum PCLCommandStatus ucPCLCommandStatus;
enum ControlCardReaderStatus ucControlCardReaderStatus;
enum TRUE_OR_FALSE ucCoinResponseStatus;
enum PulseOutType ucPulseOutType;
enum NayaxLabel ucNayaxWaitLabel;
enum TRUE_OR_FALSE ucCoinOutEnable;
enum TRUE_OR_FALSE ucWaitNextPulse;
enum TRUE_OR_FALSE ucRelayOutputStatus;
enum TRUE_OR_FALSE ucIsMultiPulseAdBlueMode;
enum TRUE_OR_FALSE ucCoinOutputStatus;


typQueuePoint EventQueuePoint;
typQueuePoint CoinInBufferPoint;
typQueuePoint CoinOutBufferPoint;
typQueuePoint ucCoinInBufferPoint;
typNayaxConfig nayaxConfig;


uint8_t ucCoinDataBuffer[16];
uint8_t ucCoinInBuffer[64];
uint8_t ucCoinChannelReply[5];
uint8_t	ucQueryCoinNoResponseCount;
uint8_t ucCoinNoResponseCount;
uint8_t ucTotalCardCount;
uint8_t ucCurrentCoinIndex;
uint8_t ucUnsendCardCount;
uint8_t ucCoinOutChannel;
uint8_t ucSendCoinCommandIndex;


uint8_t ucMultiChannelPulses[10][5];
uint8_t ucMultiPulseIndex;
uint8_t ucMultipulseCoinIndex;

uint8_t ucNayaxAfterCoinDelay;
uint8_t ucNayaxCoinInterval;
uint16_t ui16PulseOutTimerCount;
uint16_t ui16PulseOutTimerIndex;
uint8_t ucMultiPulseDelay;





const uint8_t ucEnableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0xff,0xff,0x16};//mci使能投币机
const uint8_t ucDisableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0x00,0x00,0x14};//mci失能投币机
const uint8_t ucPollingCredit[5] = {0x02,0x00,0x01,0xE5,0x18};//mci查询
const uint8_t ucDefaultCoinBytes[16]={0x01,0x0B,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xF2};//mci查询回复
const uint8_t ucDefaultCoinChannelReply[5] = {0x01,0x00,0x02,0x00,0xFD};

const uint8_t ucNayaxCoinValues[]={10,20,50,100,200};
const uint8_t ucNayaxCoinSumValues[]={1,2,5,10,20};