#ifndef __INTERNAL_FLASH_H__
#define __INTERNAL_FLASH_H__

#include <stdio.h>
#include "gd32f30x.h"
#include "master_io.h"
#include "timer.h"
#include "libarary.h"
#include "variables.h"

/* ∂¡FLASH */
#define FMC_READ(addrx) ( *(volatile uint32_t*)(uint32_t)(addrx) )

/*========================== 2KB FLASH --255“≥====================================*/ 
#define FMC_PAGE_SIZE           ((uint16_t)0x800U)			/* bank0 2kB each page */
#define FMC_WRITE_START_ADDR    ((uint32_t)0x0807F800U)
#define FMC_WRITE_END_ADDR      ((uint32_t)0x0807FFFFU)	

/* ∂®“Âµÿ÷∑ */
#define FLASH_FRAME_ADDR 				((uint32_t)(FMC_WRITE_START_ADDR + 0x000U))
#define FLASH_PASSWORD_ADDR1 		((uint32_t)(FMC_WRITE_START_ADDR + 0x004U))
#define FLASH_PASSWORD_ADDR2 		((uint32_t)(FMC_WRITE_START_ADDR + 0x008U))
#define FLASH_COINSUM_ADDR 			((uint32_t)(FMC_WRITE_START_ADDR + 0x00CU))
#define FLASH_CARDSUM_ADDR 			((uint32_t)(FMC_WRITE_START_ADDR + 0x010U))
#define FLASH_DEBUGMODE_ADDR 		((uint32_t)(FMC_WRITE_START_ADDR + 0x014U))
#define FLASH_DEVICETYP_ADDR 		((uint32_t)(FMC_WRITE_START_ADDR + 0x018U))
#define FLASH_4GMODE_ADDR 			((uint32_t)(FMC_WRITE_START_ADDR + 0x01CU))
#define FLASH_DAMDELAY_ADDR 		((uint32_t)(FMC_WRITE_START_ADDR + 0x020U))

#define FLASH_SerialNumber_ADDR1 		((uint32_t)(FMC_WRITE_START_ADDR + 0x024U))
#define FLASH_SerialNumber_ADDR2 		((uint32_t)(FMC_WRITE_START_ADDR + 0x028U))
#define FLASH_SerialNumber_ADDR3 		((uint32_t)(FMC_WRITE_START_ADDR + 0x02CU))
#define FLASH_SerialNumber_ADDR4 		((uint32_t)(FMC_WRITE_START_ADDR + 0x030U))
#define FLASH_SerialNumber_ADDR5 		((uint32_t)(FMC_WRITE_START_ADDR + 0x034U))

#define FLASH_IP_ADDR1 		((uint32_t)(FMC_WRITE_START_ADDR + 0x038U))
#define FLASH_IP_ADDR2 		((uint32_t)(FMC_WRITE_START_ADDR + 0x03CU))
#define FLASH_IP_ADDR3 		((uint32_t)(FMC_WRITE_START_ADDR + 0x040U))
#define FLASH_IP_ADDR4 		((uint32_t)(FMC_WRITE_START_ADDR + 0x044U))

#define FLASH_PORT_ADDR1 		((uint32_t)(FMC_WRITE_START_ADDR + 0x048U))
#define FLASH_PORT_ADDR2 		((uint32_t)(FMC_WRITE_START_ADDR + 0x04CU))

#define FLASH_DOMAINADDTION_ADDR1 		((uint32_t)(FMC_WRITE_START_ADDR + 0x050U))
#define FLASH_DOMAINADDTION_ADDR2 		((uint32_t)(FMC_WRITE_START_ADDR + 0x054U))
#define FLASH_DOMAINADDTION_ADDR3 		((uint32_t)(FMC_WRITE_START_ADDR + 0x058U))
#define FLASH_DOMAINADDTION_ADDR4 		((uint32_t)(FMC_WRITE_START_ADDR + 0x05CU))
#define FLASH_DOMAINADDTION_ADDR5 		((uint32_t)(FMC_WRITE_START_ADDR + 0x060U))
#define FLASH_DOMAINADDTION_ADDR6 		((uint32_t)(FMC_WRITE_START_ADDR + 0x064U))
#define FLASH_DOMAINADDTION_ADDR7 		((uint32_t)(FMC_WRITE_START_ADDR + 0x068U))
#define FLASH_DOMAINADDTION_ADDR8 		((uint32_t)(FMC_WRITE_START_ADDR + 0x06CU))

#define FLASH_CONNECTTIME_ADDR 			((uint32_t)(FMC_WRITE_START_ADDR + 0x070U))
#define FLASH_CONNECTCOUNT_ADDR 		((uint32_t)(FMC_WRITE_START_ADDR + 0x074U))

//M-7.23
#define FLASH_APN_ADDR1 		((uint32_t)(FMC_WRITE_START_ADDR + 0x078U))
#define FLASH_APN_ADDR2 		((uint32_t)(FMC_WRITE_START_ADDR + 0x07CU))
#define FLASH_APN_ADDR3 		((uint32_t)(FMC_WRITE_START_ADDR + 0x080U))
#define FLASH_APN_ADDR4 		((uint32_t)(FMC_WRITE_START_ADDR + 0x084U))
#define FLASH_APN_ADDR5 		((uint32_t)(FMC_WRITE_START_ADDR + 0x088U))


/*======================= 2KB FLASH --253“≥  nayaxœ‡πÿ÷ÿ“™≤Œ =====================˝*/ 
#define FMC_NAYAX_START_ADDR    ((uint32_t)0x0807E800U)
#define FMC_NAYAX_END_ADDR      ((uint32_t)0x0807EFFFU)	

/* ∂®“Âµÿ÷∑ */
#define NAYAX_CONFIG_FRAME_ADDR 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x000U))
#define NAYAX_CONFIG_PRICE_ADDR1 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x004U))
#define NAYAX_CONFIG_PRICE_ADDR2 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x008U))
#define NAYAX_CONFIG_PRICE_ADDR3 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x00CU))

#define NAYAX_CONFIG_LAYOUT_ADDR 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x010U))

#define NAYAX_CONFIG_TITLE_ADDR1 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x014U))
#define NAYAX_CONFIG_TITLE_ADDR2 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x018U))
#define NAYAX_CONFIG_TITLE_ADDR3 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x01CU))
#define NAYAX_CONFIG_TITLE_ADDR4 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x020U))
#define NAYAX_CONFIG_TITLE_ADDR5 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x024U))
#define NAYAX_CONFIG_TITLE_ADDR6 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x028U))
#define NAYAX_CONFIG_TITLE_ADDR7 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x02CU))
#define NAYAX_CONFIG_TITLE_ADDR8 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x030U))

#define NAYAX_CONFIG_BOTTON_ADDR1 		((uint32_t)(FMC_NAYAX_START_ADDR + 0x034U))
#define NAYAX_CONFIG_BOTTON_ADDR2 		((uint32_t)(FMC_NAYAX_START_ADDR + 0x038U))

#define NAYAX_CONFIG_ZONETITLE_ADDR 			((uint32_t)(FMC_NAYAX_START_ADDR + 0x03CU))


void fmc_erase_page(uint32_t start_addr,uint32_t end_addr);
void fmc_program(uint32_t data,uint32_t addressx);
void flash_update_runconfig(void);
void flash_read_runconfig(void);
void flash_update_nayax_config(void);
void flash_read_nayax_config(void);
#endif /*__INTERNAL_FLASH_H__ */

