#include "variables.h"

uint8_t EventQueue[EVENT_QUEUE_LENGTH];				//事件队列
uint8_t CoinInBuffer[IN_BUFFER_LENGTH];				//投币机接收缓存
uint8_t PaytefInBuffer[IN_BUFFER_LENGTH];			//读卡器接收缓存
uint8_t PaytefOutBuffer[OUT_BUFFER_LENGTH];		//读卡器发送缓存
uint8_t PaytefCommandBuffer[EVENT_QUEUE_LENGTH];//读卡器命令缓冲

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

//读卡器相关变量
enum PaytefStatus ucPaytefWaitLabel;
enum PaytedEvent PaytefEventCode;


typQueuePoint PaytefInBufferPoint;
typQueuePoint PaytefCommandBufferPoint;

typRunConfig runConfig;

uint8_t ucPaytefResponseBytesCount;
uint8_t ucNayaxCommandWaitIndex;
uint8_t ui16PaytefCommunicationID;
uint8_t ucBottonID;
uint8_t ucBottonPluse;
uint8_t ucMultiPulseDelay;
uint8_t ucMultiChannelPulses[10][5];
uint8_t ucMultiPulseIndex;
uint8_t ucMultipulseCoinIndex;
//uint8_t ucMultipluseCount;

uint16_t ui16TCROverTimeCount;
uint16_t ui16TCROverTimeIndex;
uint16_t ui16BottonPrice;
uint16_t ui16StartToWaitPulse;

const uint8_t ucCoinTypeValues[]	={20,10,5,2,1};
const uint8_t ucCoinTypeValueChannel[]={6,5,4,3,2};
const uint8_t ucDefaultCommandBytes[14] = {0xFA,0xFA,0x00,0x0A,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};


//4G 模块相关变量
uint8_t Module4GInBuffer[IN_BUFFER_LENGTH];		//4G模块接收缓存
uint8_t Module4GOutBuffer[OUT_BUFFER_LENGTH];

typQueuePoint EventQueuePoint;
typQueuePoint Module4GInBufferPoint;
Module4GConfigTyp Module4GConfig;

uint8_t ucModule4GCommand;
uint8_t ucModule4GSubCommand;
uint8_t ucModule4GCommandCounter;
uint8_t ucModule4GCommandIndex;
uint8_t ucModule4GOverTimeCount;
uint8_t ucModule4GOverTimeIndex;

uint8_t ucSIMOperatorLen;
uint8_t ucServerIPLen;
uint8_t ucServerPortLen;

uint8_t ucDefaultSerialNumber[16] = "123456789abcdef";
uint8_t ucDefaultServerIP[16] = "8.135.10.183";
uint8_t ucDefaultServerPort[6] = "37212";
uint8_t ucDefaultKeepAlive[12] = "@@WaitData##";

//传感器数据
uint8_t DAMInBuffer[IN_BUFFER_LENGTH];		//SPI通讯接收传感器数据接收缓存
uint8_t DAMOutBuffer[OUT_BUFFER_LENGTH];

typQueuePoint DAMInBufferPoint;

uint8_t ucQuerySlaveNoResponseCount;

uint16_t SensorData[6][2];


//参数设置数据
uint8_t ParameterInBuffer[IN_BUFFER_LENGTH];		
uint8_t ParameterOutBuffer[OUT_BUFFER_LENGTH];

typQueuePoint ParameterInBufferPoint;

uint8_t ucParameterNoResponseCount;            

//=====================================//
/*Slave MCU Variables*/
uint8_t SlaveInBuffer[IN_BUFFER_LENGTH];
uint8_t SlaveOutBuffer[OUT_BUFFER_LENGTH];


typQueuePoint SlaveInBufferPoint;

uint8_t IsGroup1Ready;
uint8_t WaterPressureSensor_Group1;
uint8_t AirPressureSensor_Group1;
uint8_t SuctionSensor_Group1;
uint8_t WaterPressureSensor_Group2;
uint8_t AirPressureSensor_Group2;
uint8_t SuctionSensor_Group2;

uint8_t ucPrintDebugFlag;
uint8_t ucProcessSPIDataFlag;
uint8_t ucQueryDAMFlag;






//=====================================//

