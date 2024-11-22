#include "variables.h"

uint8_t EventQueue[EVENT_QUEUE_LENGTH];	//事件队列缓冲区
typQueuePoint EventQueuePoint;					//事件队列

	//============================COIN=========================================
uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存
uint8_t SendCoinDataBuffer[SEND_COIN_BUFFER_LENGTH];//已投币队列缓存
uint8_t ucCoinDataBuffer[16];
uint8_t COIN_CHANNEL[6];//脉冲输出通道数组

typQueuePoint CoinInBufferPoint;//投币机接收队列
typQueuePoint SendCoinDataBufferPoint;//已投币队列

enum CoinValidatorStatus ucCoinValidatorStatus;//投币机状态
enum PulseOutType ucPulseOutType;	//脉冲类型
enum CashType ucCashType;					//币种类型

uint8_t ucSendCoinCommandIndex;//投币命令发送等待
uint8_t ucQueryCoinNoResponseCount;//查询无响应次数
uint8_t ucCurrentCoinIndex;
uint8_t ucCoinOutChannel;//投币脉冲输出通道
uint8_t ucCoinOutEnable;//投币脉冲输出使能
uint8_t ucRelayOutputStatus;//继电器状态

uint16_t ui16PulseOutTimerIndex;//脉冲宽度计数值

//============================================FLASH=================================================
typSystemConfig runConfig;
typSystemConfig FlashConfig;

//============================TELEVEND=========================================
uint8_t TelevendInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
uint8_t TelevendOutBuffer[OUT_BUFFER_LENGTH];		//读卡器发送缓存
uint8_t TelevendCommandBuffer[EVENT_QUEUE_LENGTH];//读卡器命令缓冲

uint8_t TelevendRecordBuffer[2][SEND_COIN_BUFFER_LENGTH];

typQueuePoint TelevendInBufferPoint;//读卡器接收队列
typQueuePoint TelevendCommandBufferPoint;//读卡器命令队列
typQueuePoint TelevendRecordBufferPoint;

uint8_t ucTelevendCommandWaitIndex;//命令发送等待时间
uint8_t ucMultiPulseDelay;//脉冲间隔延时时间
uint8_t ucMultiChannelPulses[10][5];//脉冲矩阵
uint8_t ucMultiPulseIndex;
uint8_t ucMultipulseCoinIndex;

uint16_t ui16AdBlueFlowDelayCount;//流量等待延时时间
uint16_t ui16TCROverTimeCount;//命令超时阈值
uint16_t ui16TCROverTimeIndex;//命令超时计数

	//============================PAYTEF=========================================
enum PaytefStatus ucPaytefWaitLabel;
enum PaytedEvent PaytefEventCode;

uint8_t ucVersionValue[3];
uint8_t ucPaytefCommunicationID;
uint8_t ucPaytefResponseBytesCount;
uint8_t ucBottonID;
uint8_t ucBottonPluse;
uint8_t ucLayoutBottonCount;

uint16_t ui16BottonPrice;
uint16_t ui16StartToWaitPulse;
uint16_t ui16LayoutPrice[8];

const uint8_t ucCoinTypeValues[]	={20,10,5,2,1};
const uint8_t ucCoinTypeValueChannel[]={6,5,4,3,2};
const uint16_t u16CoinTypeValues[]	={0,10,20,50,100,200};

//====================================NAYAX=======================
typNayaxConfig nayaxConfig;

uint8_t ucNayaxWaitLabel;
uint8_t ucNayaxResponseBytesCount;
uint8_t  ucIsFoundReset;
uint8_t ucNayaxDeviceSourceHigh;
uint8_t ucNayaxDeviceSourceLow;
uint8_t ucNayaxAmitSourceHigh;
uint8_t ucNayaxAmitSourceLow;
uint8_t ucNayaxResponseID;
uint8_t ucResponseFunctionCode;
uint8_t ucResponseMDBCode;
uint8_t ucNayaxCommunicationID;

uint8_t ucIsToResetParameter;
uint8_t ucIsSendPriceMessage;
uint8_t ucIsChangingLayout;
uint8_t ucCurrentAdBlueLtrIndex;
uint8_t ucNayaxSendCoinStatus;
uint8_t ucCoinNayaxID;
uint8_t ucNayaxCoinInterval;
uint8_t ucNayaxAfterCoinDelay;

uint8_t NayaxBottonID;

uint16_t ui16TouchlessCardValue;
uint16_t ui16CurrentAdBluePulses;

//====================================4G 模块相关变量==================================================
uint8_t Module4GInBuffer[IN_BUFFER_LENGTH];		//4G模块接收缓存
uint8_t Module4GOutBuffer[OUT_BUFFER_LENGTH];
uint8_t Module4GCommandBuffer[IN_BUFFER_LENGTH];

typQueuePoint Module4GInBufferPoint;
typQueuePoint Module4GCommandBufferPoint;

uint8_t ucModule4GCommand;
uint8_t ucModule4GSubCommand;
uint8_t ucModule4GCommandCount;
uint8_t ucModule4GCommandIndex;
uint8_t ucModule4GOverTimeCount;
uint8_t ucModule4GOverTimeIndex;
uint8_t Alarm[7];
uint8_t IsConnectServer;
uint8_t IsProcessReceive;
uint8_t processNextSubCommand;

//M-7.25
uint8_t Signal_Strength;

uint16_t ucTCPConnectDelayIndex;
uint16_t ucTCPConnectDelayCount;
uint16_t ucTCPReceiveIndex;
uint16_t ucTCPReceiveCount;

const uint8_t ucDefaultConnectTime[10] = "23:00:00";
const uint8_t ucDefaultSerialNumber[20] = "123456789abcdef";
const uint8_t ucDefaultDomainAddtion[32] = "www.airservservertest.cn";
const uint8_t ucDefaultAPN[20] = "UNINET";
const uint8_t ucDefaultServerIP[16] = "47.116.190.252";
const uint8_t ucDefaultServerPort[6] = "7000";
const uint8_t ucDefaultKeepAlive[16] = "@@WaitData##\r\n";

//=========================================传感器数据==================================================
uint8_t DAMInBuffer[IN_BUFFER_LENGTH];		//I2C通讯接收传感器数据接收缓存
uint8_t DAMOutBuffer[OUT_BUFFER_LENGTH];

uint8_t ReceiveLen;
float SSensorData[6];
int16_t SensorData[6];
uint16_t ucDAMCommandWaitIndex;

//============================================RTC数据=================================================
uint8_t CurrentTime[8];

//============================================触摸屏数据=================================================
uint8_t TouchScreenOutBuffer[OUT_BUFFER_LENGTH];
uint8_t TouchScreenInBuffer[IN_BUFFER_LENGTH];

typQueuePoint TouchScreenInBufferPoint;
TouchScreenTyp TouchScreenRunConfig;

uint8_t isUpdataConfig;
uint16_t SendSensorDataIndex;

uint8_t ucDefaultReturnMainScreen[8] = {0xA5,0x5A,0x04,0x80,0x03,0x00,0x00};

//============================================OTA=================================================
uint8_t OTABuffer[OTA_BUFFER_LENGTH];

RemoteUpdataTyp RemoteUpdataConfig;

uint8_t RemoteVersion[3];
uint8_t PackageWriteApp;
uint8_t RemoteUpdataFlag;

uint16_t PackageId;
uint16_t PackageSize;
uint16_t PackageSum;

//============================================BATT=================================================
uint8_t BattChargeFlag;
uint16_t BattChargeIndex;
uint16_t BattChargeCount;
//==============================================END==================================================//

