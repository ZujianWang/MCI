#ifndef __SLAVE_MASTER_COMMUNICATION_H__
#define __SLAVE_MASTER_COMMUNICATION_H__

#include "gd32f30x.h"
#include "libarary.h"
#include "variables.h"

#define SSPI0_GPIO_PORT           GPIOA
#define SSPI0_MOSI_PIN            GPIO_PIN_7
#define SSPI0_MISO_PIN            GPIO_PIN_6
#define SSPI0_SCK_PIN             GPIO_PIN_5
#define SSPI0_NSS_PIN             GPIO_PIN_4

void SlaveSPICommunicationInit();


#endif /*__MASTER_SLAVE_COMMUNICATION_H__ */

