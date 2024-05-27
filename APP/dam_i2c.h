#ifndef __MASTER_DAM_H__
#define __MASTER_DAM_H__

#include "gd32f30x.h"
#include "string.h"
#include "master_io.h"
#include "parameter_spi.h"
#include "libarary.h"
#include "variables.h"

#define DAM_MIN_FRAME_LEN 	14

#define DAM_FRAME_HEADER		0x5A

#define DAM_FRAME_COMMAND_DEBUG		0x01
#define DAM_FRAME_COMMAND_DAM			0x02

#define I2C_SPEED      100000
#define I2C0_OWN_ADDR  0x55

void Master_DAM_I2C_Init();
void Master_I2C_ReceiveData(uint8_t *data,uint8_t rxlen,uint8_t address);
void i2c_write_byte(uint8_t i2c_addr, uint8_t i2c_data);


void RequestDAMSensorCommand();
void ProcessDAMSensorData();

#endif /*__MASTER_DAM_H__ */

