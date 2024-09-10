#include "variables.h"

uint8_t EventQueue[EVENT_QUEUE_LENGTH];			//事件队列
typQueuePoint EventQueuePoint;//事件队列


uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存

typQueuePoint CoinInBufferPoint;//投币机队列
typQueuePoint SendCoinDataBufferPoint;

enum CoinValidatorStatus ucCoinValidatorStatus;//投币机状态
enum PulseOutType ucPulseOutType;
enum CoinType ucCoinType;

const uint8_t ucEnableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0xff,0xff,0x16};//mci使能投币机
const uint8_t ucDisableCoinChannel[7] = {0x02,0x02,0x01,0xe7,0x00,0x00,0x14};//mci失能投币机
const uint8_t ucPollingCredit[5] = {0x02,0x00,0x01,0xE5,0x18};//mci查询
const uint8_t ucDefaultCoinBytes[16]={0x01,0x0B,0x02,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0xF2};//投币机查询回复
const uint8_t ucDefaultCoinChannelReply[5] = {0x01,0x00,0x02,0x00,0xFD};//投币机使能/失能回复

uint8_t ucSendCoinCommandIndex;
uint8_t ucQueryCoinNoResponseCount;
uint8_t ucCoinDataBuffer[16];
uint8_t SendCoinDataBuffer[32];
uint8_t ucCurrentCoinIndex;
uint8_t ucCoinOutChannel;
uint8_t ucCoinOutEnable;
uint8_t ucRelayOutputStatus;
uint16_t ui16PulseOutTimerCount;
uint16_t ui16PulseOutTimerIndex;

//====================================读卡器相关变量===================================================
uint8_t PaytefInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
uint8_t PaytefOutBuffer[OUT_BUFFER_LENGTH];		//读卡器发送缓存
uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];//读卡器命令缓冲

typQueuePoint PaytefInBufferPoint;
typQueuePoint PaytefCommandBufferPoint;
typRunConfig runConfig;

enum PaytefStatus ucPaytefWaitLabel;
enum PaytedEvent PaytefEventCode;

uint8_t ucPaytefResponseBytesCount;
uint8_t ucPaytefCommandWaitIndex;
uint8_t uiPaytefCommunicationID;
uint8_t ucBottonID;
uint8_t ucBottonPluse;
uint8_t ucMultiPulseDelay;
uint8_t ucMultiChannelPulses[10][5];
uint8_t ucMultiPulseIndex;
uint8_t ucMultipulseCoinIndex;
//uint8_t ucMultipluseCount;
uint8_t ucVersionValue[3];

uint16_t ui16TCROverTimeCount;
uint16_t ui16TCROverTimeIndex;
uint16_t ui16BottonPrice;
uint16_t ui16StartToWaitPulse;
uint16_t ui16AdBlueFlowDelayCount;

const uint8_t ucCoinTypeValues[]	={20,10,5,2,1};
const uint8_t ucCoinTypeValueChannel[]={6,5,4,3,2};
const uint8_t ucDefaultCommandBytes[14] = {0xFA,0xFA,0x00,0x0A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};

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
uint8_t SIMOperator[10];
uint8_t ucSIMOperatorLen;
uint8_t Alarm[7];
uint8_t IsConnectServer;
uint8_t IsProcessReceive;
uint8_t processNextSubCommand;

uint16_t ucTCPConnectDelayIndex;
uint16_t ucTCPConnectDelayCount;

uint16_t ucTCPReceiveIndex;
uint16_t ucTCPReceiveCount;

//M-7.25
uint8_t Signal_Strength;

uint8_t ucDefaultConnectTime[8] = "23:00:00";
uint8_t ucDefaultSerialNumber[20] = "123456789abcdef";
uint8_t ucDefaultDomainAddtion[32] = "www.airservservertest.cn";
uint8_t ucDefaultAPN[20] = "UNINET";
uint8_t ucDefaultServerIP[16] = "47.116.190.252";
uint8_t ucDefaultServerPort[6] = "7000";
uint8_t ucDefaultKeepAlive[16] = "@@WaitData##\r\n";

//=========================================传感器数据==================================================
uint8_t DAMInBuffer[IN_BUFFER_LENGTH];		//I2C通讯接收传感器数据接收缓存
uint8_t DAMOutBuffer[OUT_BUFFER_LENGTH];

uint16_t ucDAMCommandWaitIndex;
uint16_t ucDAMCommandWaitCount;
//uint8_t ucQuerySlaveNoResponseCount;

int16_t SensorData[6];
float SSensorData[6];
uint8_t ReceiveLen;

//============================================RTC数据=================================================
uint8_t CurrentTime[8];

//============================================触摸屏数据=================================================
uint8_t TouchScreenOutBuffer[OUT_BUFFER_LENGTH];
uint8_t TouchScreenInBuffer[IN_BUFFER_LENGTH];

typQueuePoint TouchScreenInBufferPoint;
TouchScreenTyp TouchScreenRunConfig;
FlashConfigTyp FlashConfig;

uint16_t SendSensorDataIndex;
uint8_t isPassWordMode;
uint8_t PassWordCount;
uint16_t PassWordDelayIndex;
uint8_t isEnterPassWordScreen;
uint16_t EnterPassWordDelayIndex;
uint8_t isPassWordERR;
uint16_t PassWordERRDelayIndex;

uint8_t isUpdataConfig;

uint8_t ucDefaultPassWord[8] = "airserv1";
uint8_t ucDefaultReturnMainScreen[8] = {0xA5,0x5A,0x04,0x80,0x03,0x00,0x00};

//============================================FLASH=================================================


//============================================OTA=================================================
uint8_t OTABuffer[OTA_BUFFER_LENGTH];

uint8_t RemoteVersion[3];
uint8_t PackageWriteApp;
uint8_t RemoteUpdataFlag;

uint16_t PackageId;
uint16_t PackageSize;
uint16_t PackageSum;

RemoteUpdataTyp RemoteUpdataConfig;

//============================================BATT=================================================
uint8_t BattChargeFlag;
uint16_t BattChargeIndex;
uint16_t BattChargeCount;
//==============================================END==================================================//

