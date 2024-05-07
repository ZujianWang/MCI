#ifndef __PARAMETERSETTING_H__
#define __PARAMETERSETTING_H__

#include "gd32f30x.h"
#include "libarary.h"
#include "variables.h"

//#define USE_PARAMETER_SAVE

#define PARAMETER_FRAME_MIN_LENGTH		20

#define MAIN_FRAME_HEADER		0xFA
#define CARD_FRAME_HEADER		0xF5


#define SET_PARAMETER						0x00
#define QUERY_CARD_RECORD				0x01
#define SET_ACCOUNT							0x02
#define GET_PARAMETER						0x03
#define GET_ACCOUNT							0x04
//#define SET_BLACK_ACCOUNT			0x05
//#define GET_BLACK_ACCOUNT			0x06
#define SET_RUN_SETTINGS				0x07
#define GET_RUN_SETTINGS				0x08
#define SET_ADBLUE_SETTINGS			0x09
#define GET_ADBLUE_SETTINGS			0x0A
#define GET_TRANSACTION_DATA		0x0C
#define SET_NAYAX_SETTINGS			0x0D
#define GET_NAYAX_SETTINGS			0x0E

void ProccessParameterUARTInBuffer();



#endif /*__PARAMETERSETTING_H__ */

