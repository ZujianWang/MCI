#ifndef __MASTER_SLAVE_COMMUNICATION_H__
#define __MASTER_SLAVE_COMMUNICATION_H__

#include "gd32f30x.h"

#define MSPI1_GPIO_PORT           GPIOB
#define MSPI1_MOSI_PIN            GPIO_PIN_15
#define MSPI1_MISO_PIN            GPIO_PIN_14
#define MSPI1_SCK_PIN             GPIO_PIN_13
#define MSPI1_NSS_PIN             GPIO_PIN_12

void MasterSPICommunicationInit();

#endif /*__MASTER_SLAVE_COMMUNICATION_H__ */

