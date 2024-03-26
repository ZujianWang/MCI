#include "variables.h"

uint8_t EventQueue[EVENT_QUEUE_LENGTH];				//事件队列
uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存
uint8_t CoinOutBuffer[OUT_BUFFER_LENGTH];			//投币机发送缓存
uint8_t PaytefInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
uint8_t PaytefOutBuffer[OUT_BUFFER_LENGTH];		//读卡器发送缓存
uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];//读卡器命令缓冲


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
enum ResponseFunctionCode ucResponseFunctionCode;
enum TransactionType ucTransactionType;
enum typedefsession ucSessionStatus;



typQueuePoint EventQueuePoint;
typQueuePoint CoinInBufferPoint;
typQueuePoint PaytefInBufferPoint;
typQueuePoint ucCoinInBufferPoint;
typQueuePoint PaytefCommandBufferPoint;
typNayaxConfig nayaxConfig;
typRunConfig runConfig;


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
uint8_t ucNayaxCommandWaitIndex;

uint8_t ucNayaxResponseBytesCount;
uint16_t ui16TCROverTimeCount;
uint16_t ui16TCROverTimeIndex;
uint8_t ucBootAppVersion[4];
uint16_t ui16StartToWaitPulse;
uint16_t ui16TouchlessCardValue;//未初始化
uint16_t ui16CurrentUpdatePackageID;
uint16_t ui16CashValue;//未初始化
uint16_t ui32PreauthorizePulseCount;

const uint8_t ucEnableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0xff,0xff,0x16};//mci使能投币机
const uint8_t ucDisableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0x00,0x00,0x14};//mci失能投币机
const uint8_t ucPollingCredit[5] = {0x02,0x00,0x01,0xE5,0x18};//mci查询
const uint8_t ucDefaultCoinBytes[16]={0x01,0x0B,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xF2};//mci查询回复
const uint8_t ucDefaultCoinChannelReply[5] = {0x01,0x00,0x02,0x00,0xFD};

const uint8_t ucNayaxCoinValues[5]={10,20,50,100,200};
const uint8_t ucNayaxCoinSumValues[5]={1,2,5,10,20};

const uint8_t ucDefaultACKBytes[9] = {0xFA,0xFA,0x00,0x05,0x00,0x01,0x00,0x09,0x54 };//初始回复的ACK
//Header(2)Length(2),Option(1:00),Code(1),Data(n),CRC(2)
const uint8_t ucDefaultCommandBytes[8] = {0xFA,0xFA,0x00,0x04,0x00,0x08,0x52,0x8C };
const uint8_t ucDefaultKeepAliveCommandBytes[9] = {0xFA,0xFA,0x00,0x05,0x00,0x02,0x00,0xF9,0x54 };
//[MainVersion][BootVersion][SerialNumber]
const uint8_t ucDefaultMCIInfoBytes[44] = {
	0xFA,0xFA,0x00,0x28,0x00,0x03,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x11,0x11,0x11,0x11,0x11,0x11,
	0x11,0x11,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00 };
const uint8_t ucDefaultBeginSessionCommandBytes[13] = {0xFA,0xFA,0x00,0x09,0x00,0x12,0x00,0x00,0x00,0x00,0x00,0xC4,0xC2 }; 
const uint8_t ucDefaultStartTransactionCommandBytes[13] = {0xFA,0xFA,0x00,0x09,0x00,0x15,0x00,0x00,0x00,0x00,0x64,0x98,0xC2 };
const uint8_t ucDefaultCoinSummaryCommandBytes[24] = {
	0xFA,0xFA,0x00,0x14,0x00,0x13,0x00,0x00,0x00,0x02,
	0x16,0x07,0x01,0x00,0x00,0x00,0x16,0x07,0x01,0x08,
	0x00,0x00,0xA0,0xBA };
const uint8_t ucDefaultTCPConnectionCommandBytes[28] = {
	0xFA,0xFA,0x00,0x18,0x00,0x31,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,
	0x00,0x00,0x00,0x00,0x00,0x00,0xA0,0xBA };
const uint8_t ucDefaultEndSessionCommandBytes[9] = {0xFA,0xFA,0x00,0x05,0x00,0x17,0x00,0x69,0x5A };
const uint8_t ucDefaultQueryFirmwareCommandBytes[10] = {0xFA,0xFA,0x00,0x06,0x00,0x18,0x00,0x00,0x52,0x8C };

const uint16_t ui16DefaultNayaxOverTimeCount[] = {5,6,5,40,40,40,40,40,5,5,
	5,5,10,10,10,5,10,5,10,60,
	60,60,5,60,60,5};
