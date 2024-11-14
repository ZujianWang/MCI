#ifndef __OTA_H__
#define __OTA_H__

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "gd32f30x.h"
#include "Internal_flash.h"
#include "libarary.h"
#include "variables.h"
#include "string.h"
#include "stdio.h"
#include "stdint.h"

/* 2KB FLASH ตฺ254าณ*/ 
#define FMC_PAGE_SIZE           	((uint16_t)0x800U)			/* bank0 2kB each page */
#define FMC_OTADATA_START_ADDR    ((uint32_t)0x0807F000U)
#define FMC_OTADATA_END_ADDR      ((uint32_t)0x0807F7FFU)	

#define OTA_JUMP_ADDR 			((uint32_t)(FMC_OTADATA_START_ADDR + 0x000U))
#define OTA_JUMPFLAG_ADDR 	((uint32_t)(FMC_OTADATA_START_ADDR + 0x004U))

#define OTA_APP1_ADDR  					0x08000000
#define OTA_APP2_ADDR  					0x08028000
#define OTA_APP3_ADDR  					0x08050000
#define OTA_APPJUMP_OFFSET1			0x28000U
#define OTA_APPJUMP_OFFSET2			0x50000U
#define OTA_JUMPFLAG_VALUE			0xABCDABCD

#define APP1	0xCC
#define APP2	0xCA
#define APP3	0xCB
#define APP_SIZE	80

#define OTA_HEADER1 0xFC
#define OTA_HEADER2 0xFA

void fmc_erase_ota_pages(void);
void update_ota_page(uint32_t addr,uint8_t isJump);

void fmc_erase_otaapp_pages(uint8_t appValue);
void ota_write_package(uint8_t appvalue,uint16_t packageId,uint8_t *buffer,uint16_t size);

uint8_t GenerateRemoteStartCommand(void);
uint8_t GenerateRemotePackageCommand(void);
uint8_t GenerateRemoteEndCommand(void);
uint8_t processRemoteUpdataStart(void);
uint8_t processRemoteUpdataData(void);
uint8_t processRemoteUpdataEnd(void);
#endif /*__OTA_H__ */

