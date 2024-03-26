#ifndef __VARIABIES_H__
#define __VARIABIES_H__

#include <stdint.h>

#define DEBUG
//#define COIN_DEBUG

#define IN_BUFFER_LENGTH 	1024	//接收缓存长度
#define OUT_BUFFER_LENGTH 256		//发送缓存长度
#define EVENT_QUEUE_LENGTH 16		//事件队列长度

#define POLYNOMIAL_CCITT	0x1021 // x^16 + x^12 + x^5 + 1
#define SEED_CCITT					0


/*后面挪到Nayax.c*/
//500ms,延时2s
#define NAYAX_COIN_INTERNAL		2*2
#define PULSE_OUT_TIMER_COUNT	6
//在100ms定时器延时5*100=500ms
#define TELEVEND_CMD_DELAY				5

/****************/

typedef struct
{
	uint16_t Head;								//环形缓冲头指针
	uint16_t Tail;								//环形缓冲尾指针    
	uint16_t QueueLen;						//环形缓冲队列长度
	uint16_t Len;									//环形缓冲长度
}typQueuePoint;
enum EventId//事件ID
{
	SEND_COIN_COMMAND=1,
	CHECK_COIN_UART_BUFFER=2,
	SEND_PAYTEF_COMMAND,
	CHECK_PAYTEF_UART_BUFFER,
	EVENTID
};
enum CoinValidatorStatus//投币机状态
{
	INITIALIZE_COIN_VALIDATOR=0,
	QUERY_COIN_VALIDATOR=1,
	DISABLE_COIN_VALIDATOR=2,
	CARD_VALUE_COIN_VALIDATOR=3,
	UNKNOW_COIN_STATUS=4
};
enum PCLCommandStatus//PCL状态
{
	PCL_COMMAND_UNKNOWN=0,
	PCL_COMMAND_DISABLED=1,
	PCL_COMMAND_ENABLED=2,
	PCL_COMMAND_QUERY=3
};
enum ControlCardReaderStatus//设备状态
{
	ALL_DEVICE_NORMAL_STATUS=0,
	COIN_VALIDATOR_STOP=1,
	MAG_CARD_STOP=2,
	TOUCHLESS_CARD_STOP=3
};
enum TRUE_OR_FALSE
{
	FALSE,
	TRUE
};
enum ProcessStatus
{
	COMMAND_COIN_RETURN=0,
	QUERY_COIN_RETURN,
	UNKNOW_COIN_RETURN,
	COMMAND_PCL_RETURN
};
enum PulseOutType
{
	PULSE_OUT_NA,
	PULSE_OUT_COIN,
	PULSE_OUT_MAG_CARD,
	PULSE_OUT_TOUCHLESS_CARD,
	PULSE_OUT_TOUCHLESS_ADBLUE,
	PULSE_OUT_MAG_CARD_ADBLUE
};
enum NayaxLabel
{
	TELEVEND_CMD_IDLE						=0x00,
	TELEVEND_CMD_RESET					=0x01,
	TELEVEND_CMD_KEEP_ALIVE			=0x02,
	TELEVEND_CMD_INFO						=0x03,
	TELEVEND_CMD_QUERY_MCI_PARA	=0x04,
	TELEVEND_CMD_QUERY_PLC_PARA	=0x05,
	TELEVEND_CMD_UPLOAD_MCI_PARA=0x06,
	TELEVEND_CMD_UPLOAD_PLC_PARA=0x07,
	TELEVEND_CMD_TIME						=0x08,
	TELEVEND_CMD_ALARM					=0x09,
	TELEVEND_CMD_ENABLE					=0x0A,
	TELEVEND_CMD_DISABLE				=0x0B,
	TELEVEND_CMD_NORMAL_SESSION	=0x0C,
	TELEVEND_CMD_AUTH_SESSION		=0x0D,
	TELEVEND_CMD_SUMMARY				=0x0E,
	TELEVEND_CMD_QUERY_CARD			=0x0F,
	TELEVEND_CMD_START_TRANS		=0x10,
	TELEVEND_CMD_QUERY_TRANS		=0x11,
	TELEVEND_CMD_END_SESSION		=0x12,
	TELEVEND_CMD_START_TCP			=0x13,
	TELEVEND_CMD_CLOSE_TCP			=0x14,
	TELEVEND_CMD_SEND_TCP_DATA	=0x15,
	TELEVEND_CMD_RECE_TCP_DATA	=0x16,
	TELEVEND_CMD_QUERY_TCP			=0x17,
	TELEVEND_CMD_QUERY_FIRMWARE	=0x18,
	TELEVEND_CMD_COIN_TRANS			=0x19
};
typedef struct														
{
	uint16_t ui16ParameterIniFlag;							//=2	
	uint8_t ucSerialNumber[16];
	//0-最小金额，4-最大金额
	uint16_t ui16Price[6];
	uint16_t ui16DefaultPrice;

	//增加FTP地址/用户名/密码参数
	uint8_t ucFTPName[24];
	uint8_t ucUserName[16];
	uint8_t ucPassword[24];
	uint8_t ucSettingFileName[16+4];
	uint8_t ucFirmwareDirectory[16];
	uint8_t ucConnectDateTime[3];
	//20200102: ??????---????????
	//TempValue为价格改变单位，默认为10，1位小数
	uint8_t ucTempValue;
	//增加参数 远程服务器的IP地址和端口参数
	uint8_t ucServerIP[16];
	uint16_t ui16ServerPort;
	//增加AirServe域名数字-->改成32长度
	uint8_t ucDomainAddtion[32];
	//投币输出脉冲与读卡器无关，增加投币累加值
	uint16_t ui16CoinSumFlag;
	uint16_t ui16CoinSum;
	//增加价格的多语言输入设置10字节
	uint8_t ucWordPrice[10];
	uint8_t ucLayoutID;
	uint8_t ucButtonCount;
	//第1个字节为长度标识
	uint8_t ucLayoutTitle[26];
	//Max=6*3*12=216
	uint8_t ucLayoutZoneText[6][3][12];
	uint8_t ucButtonID[8];
	uint16_t ui16MaxPrice;
	uint16_t ui16MinPrice;
	//修改NayaxConfig校验和位置
	uint16_t ui16CheckSum;			//=2	 
}typNayaxConfig;

enum ResponseFunctionCode
{
	TELEVEND_CODE_NA							=0x00,
	TELEVEND_CODE_RESET						=0x01,
	TELEVEND_CODE_KEEP_ALIVE			=0x02,
	TELEVEND_CODE_INFO						=0x03,
	TELEVEND_CODE_QUERY_MCI_PARA	=0x04,
	TELEVEND_CODE_QUERY_PLC_PARA	=0x05,
	TELEVEND_CODE_UPLOAD_MCI_PARA	=0x06,
	TELEVEND_CODE_UPLOAD_PLC_PARA	=0x07,
	TELEVEND_CODE_TIME						=0x08,
	TELEVEND_CODE_ALARM						=0x09,
	TELEVEND_CODE_ENABLE					=0x10,
	TELEVEND_CODE_DISABLE					=0x11,
	TELEVEND_CODE_BEGIN_SESSION		=0x12,
	TELEVEND_CODE_SUMMARY					=0x13,
	TELEVEND_CODE_QUERY_CARD			=0x14,
	TELEVEND_CODE_START_TRANS			=0x15,
	TELEVEND_CODE_QUERY_TRANS			=0x16,
	TELEVEND_CODE_END_SESSION			=0x17,
	TELEVEND_CODE_QUERY_FIRMWARE	=0x18,
	TELEVEND_CODE_START_TCP				=0x31,
	TELEVEND_CODE_CLOSE_TCP				=0x32,
	TELEVEND_CODE_SEND_TCP_DATA		=0x33,
	TELEVEND_CODE_RECE_TCP_DATA		=0x34,
	TELEVEND_CODE_QUERY_TCP				=0x35
};
enum TransactionType
{
	TELEVEND_TRANS_IDLE,
	TELEVEND_TRANS_CARD,
	TELEVEND_TRANS_COIN,
	TELEVEND_TRANS_SUM
};
typedef struct														
{
	uint16_t ui16ParameterIniFlag;							//=2	
	uint16_t ui16NormalTouchlessCardValue;
	uint16_t ui16AdBlueFlowDelayCount;
	uint16_t ui16ContinuousOutPutDelayCount;
	uint16_t ui16CurrentAdBluePulseFactor;
	//默认脉冲数参数
	uint16_t ui16DefaultPulse;
	//脉冲价格
	uint16_t ui16OnePulsePrice;
	uint16_t ui16DefaultVolume;
	uint16_t ui16CheckSum;									//=2	 
}typRunConfig;
enum typedefsession
{
	 TELEVEND_NO_VEND_RESULT	=0,
	 TELEVEND_VEND_APPV				=1,
	 TELEVEND_VEND_DENY				=2,
	 TELEVEND_VEND_FAIL				=3,
	 TELEVEND_VEND_OT					=4,
	 TELEVEND_VEND_CANCEL			=5,
	 TELEVEND_VEND_ERROR			=6
};

extern uint8_t EventQueue[EVENT_QUEUE_LENGTH];
extern uint8_t CoinInBuffer[IN_BUFFER_LENGTH];//投币机接收缓存
extern uint8_t CoinOutBuffer[OUT_BUFFER_LENGTH];//投币机发送缓存
extern uint8_t PaytefInBuffer[IN_BUFFER_LENGTH];
extern uint8_t PaytefOutBuffer[OUT_BUFFER_LENGTH];
extern uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];

extern enum CoinValidatorStatus ucCoinValidatorStatus;
extern enum PCLCommandStatus ucPCLCommandStatus;
extern enum ControlCardReaderStatus ucControlCardReaderStatus;
extern enum TRUE_OR_FALSE ucCoinResponseStatus;
extern enum PulseOutType ucPulseOutType;
extern enum NayaxLabel ucNayaxWaitLabel;
extern enum TRUE_OR_FALSE ucCoinOutEnable;//未初始化
extern enum TRUE_OR_FALSE ucWaitNextPulse;//未初始化 
extern enum TRUE_OR_FALSE ucRelayOutputStatus;
extern enum TRUE_OR_FALSE ucIsMultiPulseAdBlueMode;
extern enum TRUE_OR_FALSE ucCoinOutputStatus;
extern enum ResponseFunctionCode ucResponseFunctionCode;
extern enum TransactionType ucTransactionType;
extern enum typedefsession ucSessionStatus;


extern typQueuePoint CoinInBufferPoint;
extern typQueuePoint PaytefInBufferPoint;
extern typQueuePoint EventQueuePoint;
extern typQueuePoint ucCoinInBufferPoint;
extern typQueuePoint PaytefCommandBufferPoint;
extern typQueuePoint PaytefInBufferPoint;

extern typNayaxConfig nayaxConfig;//未初始化
extern typRunConfig runConfig;


extern uint8_t ucCoinDataBuffer[16];
extern uint8_t ucCoinInBuffer[64];
extern uint8_t ucCoinChannelReply[5];

extern uint8_t	ucQueryCoinNoResponseCount;
extern uint8_t ucCoinNoResponseCount;
extern uint8_t ucTotalCardCount;
extern uint8_t ucCurrentCoinIndex;
extern uint8_t ucUnsendCardCount;
extern uint8_t ucCoinOutChannel;
extern uint8_t ucSendCoinCommandIndex;


extern uint8_t ucMultiChannelPulses[10][5];
extern uint8_t ucMultiPulseIndex;
extern uint8_t ucMultipulseCoinIndex;

extern uint8_t ucNayaxCommandWaitIndex;
extern uint8_t ucNayaxAfterCoinDelay;//未初始化
extern uint8_t ucNayaxCoinInterval;//未初始化
extern uint16_t ui16PulseOutTimerCount;
extern uint16_t ui16PulseOutTimerIndex;
extern uint8_t ucMultiPulseDelay;
extern uint8_t ucNayaxResponseBytesCount;
extern uint16_t ui16TCROverTimeCount;
extern uint16_t ui16TCROverTimeIndex;
extern uint8_t ucBootAppVersion[4];
extern uint8_t ucDebugBuffer[512];
extern uint16_t ui16StartToWaitPulse;
extern uint16_t ui16TouchlessCardValue;
extern uint16_t ui16CurrentUpdatePackageID;
extern uint16_t ui16CashValue;
extern uint16_t ui32PreauthorizePulseCount;


extern const uint8_t ucDefaultCoinBytes[16];
extern const uint8_t ucEnableCoinChannel[7];
extern const uint8_t ucDisableCoinChannel[7];
extern const uint8_t ucPollingCredit[5];
extern const uint8_t ucDefaultCoinChannelReply[5];

extern const uint8_t ucNayaxCoinValues[];
extern const uint8_t ucNayaxCoinSumValues[];

extern const uint8_t ucDefaultACKBytes[9];
extern const uint8_t ucDefaultCommandBytes[8];
extern const uint8_t ucDefaultKeepAliveCommandBytes[9];
extern const uint8_t ucDefaultMCIInfoBytes[44];
extern const uint8_t ucDefaultBeginSessionCommandBytes[13]; 
extern const uint8_t ucDefaultStartTransactionCommandBytes[13];
extern const uint8_t ucDefaultCoinSummaryCommandBytes[24];
extern const uint8_t ucDefaultTCPConnectionCommandBytes[28];
extern const uint8_t ucDefaultEndSessionCommandBytes[9];
extern const uint8_t ucDefaultQueryFirmwareCommandBytes[10];

extern const uint16_t ui16DefaultNayaxOverTimeCount[];





#endif /*__VARIABIES_H__ */
