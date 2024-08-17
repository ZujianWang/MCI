#include "Internal_flash.h"

/* calculate the number of page to be programmed/erased */
uint32_t PageNum = (FMC_WRITE_END_ADDR - FMC_WRITE_START_ADDR + 1) / FMC_PAGE_SIZE;

void fmc_erase_pages(void)
{
	uint32_t EraseCounter;

	/* unlock the flash program/erase controller */
	fmc_unlock();

	/* clear all pending flags */
	fmc_flag_clear(FMC_FLAG_BANK0_END);
	fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
	fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
	
	/* erase the flash pages */
	for(EraseCounter = 0; EraseCounter < PageNum; EraseCounter++)
	{
		fmc_page_erase(FMC_WRITE_START_ADDR + (FMC_PAGE_SIZE * EraseCounter));
		fmc_flag_clear(FMC_FLAG_BANK0_END | FMC_FLAG_BANK0_WPERR | FMC_FLAG_BANK0_PGERR);
	}

	/* lock the main FMC after the erase operation */
	fmc_lock();
}

void fmc_program(uint32_t data,uint32_t addressx)
{
	/* unlock the flash program/erase controller */
	fmc_unlock();

	/* program flash */
	fmc_word_program(addressx, data);
	fmc_flag_clear(FMC_FLAG_BANK0_END | FMC_FLAG_BANK0_WPERR | FMC_FLAG_BANK0_PGERR);
	/* lock the main FMC after the program operation */
	fmc_lock();
}

void flash_updata_write_frame()
{
	uint32_t temp=0;
	fmc_erase_pages();
	//写入标志位
	temp = FLASH_FRAME_VALUE;
	fmc_program(temp,FLASH_FRAME_ADDR);
	//显示屏密码
	temp = ((uint32_t)runConfig.PassWord[0]<<24)+((uint32_t)runConfig.PassWord[1]<<16)+
					((uint32_t)runConfig.PassWord[2]<<8)+runConfig.PassWord[3];
	fmc_program(temp,FLASH_PASSWORD_ADDR1);
	temp = ((uint32_t)runConfig.PassWord[4]<<24)+((uint32_t)runConfig.PassWord[5]<<16)+
					((uint32_t)runConfig.PassWord[6]<<8)+runConfig.PassWord[7];
	fmc_program(temp,FLASH_PASSWORD_ADDR2);
	//硬币和刷卡汇总
	temp = (uint32_t)runConfig.CoinSum;
	fmc_program(temp,FLASH_COINSUM_ADDR);	
	temp = (uint32_t)runConfig.CardSum;
	fmc_program(temp,FLASH_CARDSUM_ADDR);
	//运行设置
	temp = (uint32_t)runConfig.ucIsDebugMode;
	fmc_program(temp,FLASH_DEBUGMODE_ADDR);	
	temp = (uint32_t)runConfig.DeviceType;
	fmc_program(temp,FLASH_DEVICETYP_ADDR);	
	temp = (uint32_t)runConfig.Module4GContinousConnection;
	fmc_program(temp,FLASH_4GMODE_ADDR);	
	temp = (uint32_t)runConfig.DAMQueryDelaySec;
	fmc_program(temp,FLASH_DAMDELAY_ADDR);
	//序列号
	temp = ((uint32_t)runConfig.SerialNumber[0]<<24)+((uint32_t)runConfig.SerialNumber[1]<<16)+
					((uint32_t)runConfig.SerialNumber[2]<<8)+runConfig.SerialNumber[3];
	fmc_program(temp,FLASH_SerialNumber_ADDR1);
	temp = ((uint32_t)runConfig.SerialNumber[4]<<24)+((uint32_t)runConfig.SerialNumber[5]<<16)+
					((uint32_t)runConfig.SerialNumber[6]<<8)+runConfig.SerialNumber[7];
	fmc_program(temp,FLASH_SerialNumber_ADDR2);
	temp = ((uint32_t)runConfig.SerialNumber[8]<<24)+((uint32_t)runConfig.SerialNumber[9]<<16)+
					((uint32_t)runConfig.SerialNumber[10]<<8)+runConfig.SerialNumber[11];
	fmc_program(temp,FLASH_SerialNumber_ADDR3);
	temp = ((uint32_t)runConfig.SerialNumber[12]<<24)+((uint32_t)runConfig.SerialNumber[13]<<16)+
					((uint32_t)runConfig.SerialNumber[14]<<8)+runConfig.SerialNumber[15];
	fmc_program(temp,FLASH_SerialNumber_ADDR4);
	temp = ((uint32_t)runConfig.SerialNumber[16]<<24)+((uint32_t)runConfig.SerialNumber[17]<<16)+
					((uint32_t)runConfig.SerialNumber[18]<<8)+runConfig.SerialNumber[19];
	fmc_program(temp,FLASH_SerialNumber_ADDR5);
	//ip
	temp = ((uint32_t)runConfig.SeverIP[0]<<24)+((uint32_t)runConfig.SeverIP[1]<<16)+
					((uint32_t)runConfig.SeverIP[2]<<8)+runConfig.SeverIP[3];
	fmc_program(temp,FLASH_IP_ADDR1);
	temp = ((uint32_t)runConfig.SeverIP[4]<<24)+((uint32_t)runConfig.SeverIP[5]<<16)+
					((uint32_t)runConfig.SeverIP[6]<<8)+runConfig.SeverIP[7];
	fmc_program(temp,FLASH_IP_ADDR2);
	temp = ((uint32_t)runConfig.SeverIP[8]<<24)+((uint32_t)runConfig.SeverIP[9]<<16)+
					((uint32_t)runConfig.SeverIP[10]<<8)+runConfig.SeverIP[11];
	fmc_program(temp,FLASH_IP_ADDR3);
	temp = ((uint32_t)runConfig.SeverIP[12]<<24)+((uint32_t)runConfig.SeverIP[13]<<16)+
					((uint32_t)runConfig.SeverIP[14]<<8)+runConfig.SeverIP[15];
	fmc_program(temp,FLASH_IP_ADDR4);
	//PORT
	temp = ((uint32_t)runConfig.SeverPort[0]<<24)+((uint32_t)runConfig.SeverPort[1]<<16)+
					((uint32_t)runConfig.SeverPort[2]<<8)+runConfig.SeverPort[3];
	fmc_program(temp,FLASH_PORT_ADDR1);
	temp = ((uint32_t)runConfig.SeverPort[4]<<8)+runConfig.SeverPort[5];
	fmc_program(temp,FLASH_PORT_ADDR2);
	//域名
	temp = ((uint32_t)runConfig.DomainAddtion[0]<<24)+((uint32_t)runConfig.DomainAddtion[1]<<16)+
					((uint32_t)runConfig.DomainAddtion[2]<<8)+runConfig.DomainAddtion[3];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR1);
	temp = ((uint32_t)runConfig.DomainAddtion[4]<<24)+((uint32_t)runConfig.DomainAddtion[5]<<16)+
					((uint32_t)runConfig.DomainAddtion[6]<<8)+runConfig.DomainAddtion[7];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR2);
	temp = ((uint32_t)runConfig.DomainAddtion[8]<<24)+((uint32_t)runConfig.DomainAddtion[9]<<16)+
					((uint32_t)runConfig.DomainAddtion[10]<<8)+runConfig.DomainAddtion[11];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR3);
	temp = ((uint32_t)runConfig.DomainAddtion[12]<<24)+((uint32_t)runConfig.DomainAddtion[13]<<16)+
					((uint32_t)runConfig.DomainAddtion[14]<<8)+runConfig.DomainAddtion[15];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR4);
	temp = ((uint32_t)runConfig.DomainAddtion[16]<<24)+((uint32_t)runConfig.DomainAddtion[17]<<16)+
					((uint32_t)runConfig.DomainAddtion[18]<<8)+runConfig.DomainAddtion[19];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR5);
	temp = ((uint32_t)runConfig.DomainAddtion[20]<<24)+((uint32_t)runConfig.DomainAddtion[21]<<16)+
					((uint32_t)runConfig.DomainAddtion[22]<<8)+runConfig.DomainAddtion[23];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR6);
	temp = ((uint32_t)runConfig.DomainAddtion[24]<<24)+((uint32_t)runConfig.DomainAddtion[25]<<16)+
					((uint32_t)runConfig.DomainAddtion[26]<<8)+runConfig.DomainAddtion[27];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR7);
	temp = ((uint32_t)runConfig.DomainAddtion[28]<<24)+((uint32_t)runConfig.DomainAddtion[29]<<16)+
					((uint32_t)runConfig.DomainAddtion[30]<<8)+runConfig.DomainAddtion[31];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR8);
	//连接时间
	temp = ((uint32_t)runConfig.ConnectTime[0]<<16)+((uint32_t)runConfig.ConnectTime[1]<<8)+runConfig.ConnectTime[2];
	fmc_program(temp,FLASH_CONNECTTIME_ADDR);
	//连接次数
	temp = (uint32_t)runConfig.ConnectCount;
	fmc_program(temp,FLASH_CONNECTCOUNT_ADDR);
	
	//M-7.23 APN
	temp = ((uint32_t)runConfig.APN[0]<<24)+((uint32_t)runConfig.APN[1]<<16)+
					((uint32_t)runConfig.APN[2]<<8)+runConfig.APN[3];
	fmc_program(temp,FLASH_APN_ADDR1);
	temp = ((uint32_t)runConfig.APN[4]<<24)+((uint32_t)runConfig.APN[5]<<16)+
					((uint32_t)runConfig.APN[6]<<8)+runConfig.APN[7];
	fmc_program(temp,FLASH_APN_ADDR2);
	temp = ((uint32_t)runConfig.APN[8]<<24)+((uint32_t)runConfig.APN[9]<<16)+
					((uint32_t)runConfig.APN[10]<<8)+runConfig.APN[11];
	fmc_program(temp,FLASH_APN_ADDR3);
	temp = ((uint32_t)runConfig.APN[12]<<24)+((uint32_t)runConfig.APN[13]<<16)+
					((uint32_t)runConfig.APN[14]<<8)+runConfig.APN[15];
	fmc_program(temp,FLASH_APN_ADDR4);
	temp = ((uint32_t)runConfig.APN[16]<<24)+((uint32_t)runConfig.APN[17]<<16)+
					((uint32_t)runConfig.APN[18]<<8)+runConfig.APN[19];
	fmc_program(temp,FLASH_APN_ADDR5);
}

void flash_updata_read_frame()
{
	uint32_t temp=0;
	temp = FMC_READ(FLASH_PASSWORD_ADDR1);
	FlashConfig.PassWord[0] = (uint8_t)(temp>>24);
	FlashConfig.PassWord[1] = (uint8_t)(temp>>16);
	FlashConfig.PassWord[2] = (uint8_t)(temp>>8);
	FlashConfig.PassWord[3] = (uint8_t)temp;
	temp = FMC_READ(FLASH_PASSWORD_ADDR2);
	FlashConfig.PassWord[4] = (uint8_t)(temp>>24);
	FlashConfig.PassWord[5] = (uint8_t)(temp>>16);
	FlashConfig.PassWord[6] = (uint8_t)(temp>>8);
	FlashConfig.PassWord[7] = (uint8_t)temp;
	
	temp = FMC_READ(FLASH_COINSUM_ADDR);
	FlashConfig.CoinSum = (uint16_t)temp;
	temp = FMC_READ(FLASH_CARDSUM_ADDR);
	FlashConfig.CardSum = (uint16_t)temp;
	
	temp = FMC_READ(FLASH_DEBUGMODE_ADDR);
	FlashConfig.ucIsDebugMode = (uint16_t)temp;
	temp = FMC_READ(FLASH_DEVICETYP_ADDR);
	FlashConfig.DeviceType = (uint16_t)temp;
	temp = FMC_READ(FLASH_4GMODE_ADDR);
	FlashConfig.Module4GContinousConnection = (uint16_t)temp;
	temp = FMC_READ(FLASH_DAMDELAY_ADDR);
	FlashConfig.DAMQueryDelaySec = (uint16_t)temp;
	
	temp = FMC_READ(FLASH_SerialNumber_ADDR1);
	FlashConfig.SerialNumber[0] = (uint8_t)(temp>>24);
	FlashConfig.SerialNumber[1] = (uint8_t)(temp>>16);
	FlashConfig.SerialNumber[2] = (uint8_t)(temp>>8);
	FlashConfig.SerialNumber[3] = (uint8_t)temp;
	temp = FMC_READ(FLASH_SerialNumber_ADDR2);
	FlashConfig.SerialNumber[4] = (uint8_t)(temp>>24);
	FlashConfig.SerialNumber[5] = (uint8_t)(temp>>16);
	FlashConfig.SerialNumber[6] = (uint8_t)(temp>>8);
	FlashConfig.SerialNumber[7] = (uint8_t)temp;
	temp = FMC_READ(FLASH_SerialNumber_ADDR3);
	FlashConfig.SerialNumber[8] = (uint8_t)(temp>>24);
	FlashConfig.SerialNumber[9] = (uint8_t)(temp>>16);
	FlashConfig.SerialNumber[10] = (uint8_t)(temp>>8);
	FlashConfig.SerialNumber[11] = (uint8_t)temp;
	temp = FMC_READ(FLASH_SerialNumber_ADDR4);
	FlashConfig.SerialNumber[12] = (uint8_t)(temp>>24);
	FlashConfig.SerialNumber[13] = (uint8_t)(temp>>16);
	FlashConfig.SerialNumber[14] = (uint8_t)(temp>>8);
	FlashConfig.SerialNumber[15] = (uint8_t)temp;
	temp = FMC_READ(FLASH_SerialNumber_ADDR5);
	FlashConfig.SerialNumber[16] = (uint8_t)(temp>>24);
	FlashConfig.SerialNumber[17] = (uint8_t)(temp>>16);
	FlashConfig.SerialNumber[18] = (uint8_t)(temp>>8);
	FlashConfig.SerialNumber[19] = (uint8_t)temp;
	
	temp = FMC_READ(FLASH_IP_ADDR1);
	FlashConfig.SeverIP[0] = (uint8_t)(temp>>24);
	FlashConfig.SeverIP[1] = (uint8_t)(temp>>16);
	FlashConfig.SeverIP[2] = (uint8_t)(temp>>8);
	FlashConfig.SeverIP[3] = (uint8_t)temp;
	temp = FMC_READ(FLASH_IP_ADDR2);
	FlashConfig.SeverIP[4] = (uint8_t)(temp>>24);
	FlashConfig.SeverIP[5] = (uint8_t)(temp>>16);
	FlashConfig.SeverIP[6] = (uint8_t)(temp>>8);
	FlashConfig.SeverIP[7] = (uint8_t)temp;
	temp = FMC_READ(FLASH_IP_ADDR3);
	FlashConfig.SeverIP[8] = (uint8_t)(temp>>24);
	FlashConfig.SeverIP[9] = (uint8_t)(temp>>16);
	FlashConfig.SeverIP[10] = (uint8_t)(temp>>8);
	FlashConfig.SeverIP[11] = (uint8_t)temp;
	temp = FMC_READ(FLASH_IP_ADDR4);
	FlashConfig.SeverIP[12] = (uint8_t)(temp>>24);
	FlashConfig.SeverIP[13] = (uint8_t)(temp>>16);
	FlashConfig.SeverIP[14] = (uint8_t)(temp>>8);
	FlashConfig.SeverIP[15] = (uint8_t)temp;
	
	temp = FMC_READ(FLASH_PORT_ADDR1);
	FlashConfig.SeverPort[0] = (uint8_t)(temp>>24);
	FlashConfig.SeverPort[1] = (uint8_t)(temp>>16);
	FlashConfig.SeverPort[2] = (uint8_t)(temp>>8);
	FlashConfig.SeverPort[3] = (uint8_t)temp;
	temp = FMC_READ(FLASH_PORT_ADDR2);
	FlashConfig.SeverPort[4] = (uint8_t)(temp>>8);
	FlashConfig.SeverPort[5] = (uint8_t)temp;
	
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR1);
	FlashConfig.DomainAddtion[0] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[1] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[2] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[3] = (uint8_t)temp;
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR2);
	FlashConfig.DomainAddtion[4] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[5] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[6] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[7] = (uint8_t)temp;
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR3);
	FlashConfig.DomainAddtion[8] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[9] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[10] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[11] = (uint8_t)temp;
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR4);
	FlashConfig.DomainAddtion[12] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[13] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[14] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[15] = (uint8_t)temp;
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR5);
	FlashConfig.DomainAddtion[16] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[17] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[18] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[19] = (uint8_t)temp;
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR6);
	FlashConfig.DomainAddtion[20] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[21] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[22] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[23] = (uint8_t)temp;
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR7);
	FlashConfig.DomainAddtion[24] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[25] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[26] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[27] = (uint8_t)temp;
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR8);
	FlashConfig.DomainAddtion[28] = (uint8_t)(temp>>24);
	FlashConfig.DomainAddtion[29] = (uint8_t)(temp>>16);
	FlashConfig.DomainAddtion[30] = (uint8_t)(temp>>8);
	FlashConfig.DomainAddtion[31] = (uint8_t)temp;
	
	temp = FMC_READ(FLASH_CONNECTTIME_ADDR);
	FlashConfig.ConnectTime[0] = (uint8_t)(temp>>16);
	FlashConfig.ConnectTime[1] = (uint8_t)(temp>>8);
	FlashConfig.ConnectTime[2] = (uint8_t)temp;
	temp = FMC_READ(FLASH_CONNECTCOUNT_ADDR);
	FlashConfig.ConnectCount = (uint8_t)temp;
	
	//M-7.23 APN
	temp = FMC_READ(FLASH_APN_ADDR1);
	FlashConfig.APN[0] = (uint8_t)(temp>>24);
	FlashConfig.APN[1] = (uint8_t)(temp>>16);
	FlashConfig.APN[2] = (uint8_t)(temp>>8);
	FlashConfig.APN[3] = (uint8_t)temp;
	temp = FMC_READ(FLASH_APN_ADDR2);
	FlashConfig.APN[4] = (uint8_t)(temp>>24);
	FlashConfig.APN[5] = (uint8_t)(temp>>16);
	FlashConfig.APN[6] = (uint8_t)(temp>>8);
	FlashConfig.APN[7] = (uint8_t)temp;
	temp = FMC_READ(FLASH_APN_ADDR3);
	FlashConfig.APN[8] = (uint8_t)(temp>>24);
	FlashConfig.APN[9] = (uint8_t)(temp>>16);
	FlashConfig.APN[10] = (uint8_t)(temp>>8);
	FlashConfig.APN[11] = (uint8_t)temp;
	temp = FMC_READ(FLASH_APN_ADDR4);
	FlashConfig.APN[12] = (uint8_t)(temp>>24);
	FlashConfig.APN[13] = (uint8_t)(temp>>16);
	FlashConfig.APN[14] = (uint8_t)(temp>>8);
	FlashConfig.APN[15] = (uint8_t)temp;
	temp = FMC_READ(FLASH_APN_ADDR5);
	FlashConfig.APN[16] = (uint8_t)(temp>>24);
	FlashConfig.APN[17] = (uint8_t)(temp>>16);
	FlashConfig.APN[18] = (uint8_t)(temp>>8);
	FlashConfig.APN[19] = (uint8_t)temp;
}

