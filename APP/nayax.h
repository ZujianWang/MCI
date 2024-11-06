#ifndef __MCI2_NAYAX_H__
#define __MCI2_NAYAX_H__

/**
@brief: 串口处理的模块
*/
#include "gd32f30x.h"
#include "timer.h"

#include "televend.h"
#include "master_io.h"
#include "master_rtc.h"
#include "Internal_flash.h"
#include "libarary.h"
#include "variables.h"

#define NAYAX_DEFAULT_LAYOUT			1
#define NAYAX_PRODUCT_CODE				0
#define DEFAULT_TOUCHLESS_CARD_VALUE		100
//Timer=1s
#define NAYAX_COIN_INTERNAL				9

//INDEX
#define NAYAX_OPTION_INDEX					2
#define NAYAX_PACKAGE_ID_INDEX			3
#define NAYAX_SOURCE_INDEX					4
#define NAYAX_SOURCE_LSB_INDEX			5
#define NAYAX_DEST_INDEX						6
#define NAYAX_DEST_LSB_INDEX				7
#define NAYAX_FUNCTION_CODE_INDEX		8
#define NAYAX_PRICE_INDEX						11
#define NAYAX_PRODUCT_INDEX					13
#define NAYAX_MODEL_INDEX						15
#define NAYAX_SN_INDEX							NAYAX_MODEL_INDEX+20
#define NAYAX_VERSION_INDEX					NAYAX_SN_INDEX+20

//ACK Replay Code
#define NAYAX_ACK_PASS						0x00


//FunctionCode
#define NAYAX_ACK_CODE						0x00
#define NAYAX_RESET_CODE					0x01
#define NAYAX_CONFIG_CODE					0x06
#define NAYAX_ACK_LAYOUT					0x09
#define NAYAX_MESSAGE_CODE				0x09
#define NAYAX_TRANS_DATA_CODE			0x0A
#define NAYAX_TIME_CODE						0x0D
#define NAYAX_PARAMETER_CODE			0x0E
#define NAYAX_BUTTON_EVENT_CODE		0x15
#define NAYAX_MDB_CODE						0x80

//Response MDB code
#define NAYAX_MDB_BEGIN							0x03
#define NAYAX_MDB_APPROVE						0x05
#define NAYAX_MDB_VENIED						0x06
#define NAYAX_MDB_END								0x07


//Nayax Command And Wait Label
//初始化
#define NAYAX_IDLE										0x00
#define NAYAX_WAIT_RESET							0x01
#define NAYAX_SEND_INFO								0x02
#define NAYAX_WAIT_CONFIG							0x03
//等待交易维持心跳
#define NAYAX_SEND_ALIVE							0x04
#define NAYAX_WAIT_ALIVE_ACK					0x05
//交易过程，借宿后返回心跳命令，发生超时等异常，返回初始化
#define NAYAX_SEND_ENABLE							0x06
#define NAYAX_WAIT_ENABLE_ACK					0x07
#define NAYAX_WAIT_BEGIN							0x08
#define NAYAX_SEND_BEGIN_ACK					0x09
#define NAYAX_SEND_REQUEST						0x0A
#define NAYAX_WAIT_REQUEST_ACK				0x0B
#define NAYAX_WAIT_TRANS_DATA					0x0C
#define NAYAX_SEND_TRANS_ACK					0x0D
#define NAYAX_WAIT_APPROVE						0x0E
#define NAYAX_SEND_APPROVE_ACK				0x0F
#define NAYAX_SEND_VEND_SUC						0x10
#define NAYAX_WAIT_SUC_ACK						0x11
#define NAYAX_SEND_COMPLETE						0x12
#define NAYAX_WAIT_COMPLETE_ACK				0x13
#define NAYAX_WAIT_END								0x14
#define NAYAX_SEND_END_ACK						0x15
#define NAYAX_SEND_DISABLE						0x16
#define NAYAX_WAIT_DISABLE_ACK				0x17
#define NAYAX_DENIED_REPSONSE					0x18
#define NAYAX_SEND_DENIED_ACK					0x19
#define NAYAX_SEND_GET_TIME						0x1A
#define NAYAX_WAIT_TIME_ACK						0x1B
#define NAYAX_SEND_MESSAGE						0x1C
#define NAYAX_WAIT_MESSAGE_STATUS			0x1D
#define NAYAX_DOWNLOAD_SETTING				0x1E
//延时500
#define NAYAX_WAIT_SOCKET_STATUS			0x1F
#define NAYAX_DOWNLOAD_FIRMWARE				0x20
#define NAYAX_SOCKET_STATUS_ACK				0x21
#define NAYAX_WAIT_SETTING_DATA				0x22
#define NAYAX_FTP_DATA_ACK						0x23
#define NAYAX_CONNECT_TCP_SOCKET			0x24
//延时400*100
#define NAYAX_WAIT_TCP_CONNECTION			0x25
#define NAYAX_TCP_CONNECTION_ACK			0x26
#define NAYAX_SEND_TCP_DATA						0x27
//延时100*100
#define NAYAX_WAIT_TCP_DATA						0x28
#define NAYAX_TCP_DATA_ACK						0x29
#define NAYAX_CLOSE_SOCKET						0x2A
#define NAYAX_WAIT_CLOSE_SOCKET				0x2B
#define NAYAX_CLOSE_SOCKET_ACK				0x2C
#define NAYAX_SEND_ALERT							0x2D
#define NAYAX_WAIT_ALERT_ACK					0x2E

#define NAYAX_OPEN_FTP_SOCKET					0x30
#define NAYAX_SEND_LAYOUT							0x31
#define NAYAX_WAIT_LAYOUT_ACK					0x32
#define NAYAX_SEND_COIN_REQUEST				0x3A
#define NAYAX_WAIT_FLOW_PULSE					0x3B

static const uint16_t ui16DefaultNayaxOverTimeCount[]={
	0,20,0,60/*NAYAX_WAIT_CONFIG*/,0,30,0,30,100*6,0,0,200,400,0,60,0,
	0,60,0,60,60,0,0,60,60,0,0,60,0,60,0,500,
	0,60,0,0,0,400,0,0,100,0,0,60,0,0,30,0,
	0,0,20
};



static const uint8_t ucVersionString[]={0x2e,0x2e,0x2e,0x2e,0x2e,0x2e,};
static const uint8_t ucDefaultFirmwareInfoBytes[]={0x4b,0x00,0x00,0x00,0x00,0x30,0x00,0x00,0x05,0x00,0x07,0x00,0x01,0x00,0x00,0x6d,0x61,0x72,0x73,0x68,0x61,0x6c,0x6c,0x2d,0x63,0x73,0x2d,0x73,0x64,0x6b,0x20,0x20,0x20,0x20,0x20,0x30,0x31,0x32,0x33,0x34,0x35,0x36,0x37,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x30,0x2e,0x30,0x2e,0x32,0x2e,0x33,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x20,0x58,0x3b};
static const uint8_t ucDefaultGetTimeBytes[]={0x09,0x00,0x01,0x01,0x01,0x30,0x00,0x31,0x0C,0xe6,0xff};
static const uint8_t ucDefaultKeepAliveBytes[]={0x09,0x00,0x01,0x01,0x01,0x30,0x00,0x31,0x07,0xe6,0xff};
static const uint8_t ucDefaultEnableBytes[]={0x0b,0x00,0x01,0x02,0x01,0x30,0x00,0x31,0x80,0x14,0x01,0x8d,0x97};
static const uint8_t ucDefaultACKBytes[]={0x0a,0x00,0x00,0x02,0x01,0x30,0x00,0x31,0x00,0x00,0x0e,0x39};
static const uint8_t ucDefaultLayoutACKDataBytes[]={0x0A,0x00,0x00,0x09,0x01,0x53,0x00,0x31,0x00,0x00,0xD8,0xf3};
static const uint8_t ucDefaultVendRequestBytes[]={0x0f,0x00,0x01,0x0a,0x01,0x30,0x00,0x31,0x80,0x13,0x00,0x0a,0x00,0x01,0x00,0x29,0x57};
static const uint8_t ucDefaultCashRequestBytes[]={0x0f,0x00,0x01,0x0a,0x01,0x30,0x00,0x31,0x80,0x13,0x05,0x0a,0x00,0x01,0x00,0x29,0x57};
static const uint8_t ucDefaultVendSuccessBytes[]={0x0D,0x00,0x01,0x3B,0x01,0x53,0x00,0x30,0x80,0x13,0x02,0x00,0x00,0xB7,0xCE};
static const uint8_t ucDefaultSessionCompleteBytes[]={0x0b,0x00,0x01,0x22,0x01,0x30,0x00,0x31,0x80,0x13,0x04,0xd7,0x25};
static const uint8_t ucDefaultDisableBytes[]={0x0b,0x00,0x01,0x02,0x01,0x30,0x00,0x31,0x80,0x14,0x00,0x8d,0x97};

static const uint8_t ucLayoutDesign[6][2]={{2,3},{2,2},{4,1},{4,2},{6,1},{6,2}};

//extern const uint16_t ui16DefaultNayaxOverTimeCount[];

void ResetNayaxUnit();
void SetDefaultLayoutScreen();
void putsNayaxSetting();
uint8_t ReadNayaxConfig();
uint8_t ReadNayaxRunConfig();
void SendNayaxCommand();

void ProccessNayaxUARTInBuffer();

#endif /*__MCI2_NAYAX_H__ */
