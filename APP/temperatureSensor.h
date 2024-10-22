#ifndef __MCI2_TEMPERATURESENSOR_H__
#define __MCI2_TEMPERATURESENSOR_H__

#include "gd32f30x.h"
#include <stdint.h>
#include "variables.h"
#include "libarary.h"
#include "wk2124.h"
#include "timer.h"

//外部INTERNAL   DATA:PB8  POWER:PB9(拉高)
#define INTERNAL_PORT					GPIOB
#define INTERNAL_POWER_PIN		GPIO_PIN_9
#define INTERNAL_DATA_PIN			GPIO_PIN_8

#define	Internal_Output_High		gpio_bit_set(INTERNAL_PORT,INTERNAL_DATA_PIN);
#define	Internal_Output_LOW			gpio_bit_reset(INTERNAL_PORT,INTERNAL_DATA_PIN);

//外部EXTERNAL   DATA:PE0  POWER:PE1(拉高)
#define EXTERNAL_PORT					GPIOE
#define EXTERNAL_POWER_PIN		GPIO_PIN_1
#define EXTERNAL_DATA_PIN			GPIO_PIN_0

#define	EXTERNAL_Output_High		gpio_bit_set(EXTERNAL_PORT,EXTERNAL_DATA_PIN);
#define	EXTERNAL_Output_LOW			gpio_bit_reset(EXTERNAL_PORT,EXTERNAL_DATA_PIN);

//内部温度传感器  SCL:PA8    SDA:PC9
#define I2C_SOFT_SCL_PORT  GPIOA
#define I2C_SOFT_SDA_PORT  GPIOC
#define I2C_SOFT_SCL_PIN   GPIO_PIN_8
#define I2C_SOFT_SDA_PIN   GPIO_PIN_9





void Temperture_IO_Init(void);
void GetTempertureData(void);

#endif /*__MCI2_TEMPERATURESENSOR_H__ */
