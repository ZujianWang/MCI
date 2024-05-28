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
	temp = (uint32_t)FlashConfig.FlashFrame;
	fmc_program(temp,FLASH_FRAME_ADDR);
	//显示屏密码
	temp = ((uint32_t)FlashConfig.PassWord[0]<<24)+((uint32_t)FlashConfig.PassWord[1]<<16)+
					((uint32_t)FlashConfig.PassWord[2]<<8)+FlashConfig.PassWord[3];
	fmc_program(temp,FLASH_PASSWORD_ADDR1);
	temp = ((uint32_t)FlashConfig.PassWord[4]<<24)+((uint32_t)FlashConfig.PassWord[5]<<16)+
					((uint32_t)FlashConfig.PassWord[6]<<8)+FlashConfig.PassWord[7];
	fmc_program(temp,FLASH_PASSWORD_ADDR2);
	//硬币和刷卡汇总
	temp = (uint32_t)FlashConfig.CoinSum;
	fmc_program(temp,FLASH_COINSUM_ADDR);	
	temp = (uint32_t)FlashConfig.CardSum;
	fmc_program(temp,FLASH_CARDSUM_ADDR);
	//运行设置
	temp = (uint32_t)FlashConfig.ucIsDebugMode;
	fmc_program(temp,FLASH_DEBUGMODE_ADDR);	
	temp = (uint32_t)FlashConfig.DeviceType;
	fmc_program(temp,FLASH_DEVICETYP_ADDR);	
	temp = (uint32_t)FlashConfig.Module4GContinousConnection;
	fmc_program(temp,FLASH_4GMODE_ADDR);	
	temp = (uint32_t)FlashConfig.DAMQueryDelaySec;
	fmc_program(temp,FLASH_DAMDELAY_ADDR);
	//序列号
	temp = ((uint32_t)FlashConfig.SeralNumber[0]<<24)+((uint32_t)FlashConfig.SeralNumber[1]<<16)+
					((uint32_t)FlashConfig.SeralNumber[2]<<8)+FlashConfig.SeralNumber[3];
	fmc_program(temp,FLASH_SERALNUMBER_ADDR1);
	temp = ((uint32_t)FlashConfig.SeralNumber[4]<<24)+((uint32_t)FlashConfig.SeralNumber[5]<<16)+
					((uint32_t)FlashConfig.SeralNumber[6]<<8)+FlashConfig.SeralNumber[7];
	fmc_program(temp,FLASH_SERALNUMBER_ADDR2);
	temp = ((uint32_t)FlashConfig.SeralNumber[8]<<24)+((uint32_t)FlashConfig.SeralNumber[9]<<16)+
					((uint32_t)FlashConfig.SeralNumber[10]<<8)+FlashConfig.SeralNumber[11];
	fmc_program(temp,FLASH_SERALNUMBER_ADDR3);
	temp = ((uint32_t)FlashConfig.SeralNumber[12]<<24)+((uint32_t)FlashConfig.SeralNumber[13]<<16)+
					((uint32_t)FlashConfig.SeralNumber[14]<<8)+FlashConfig.SeralNumber[15];
	fmc_program(temp,FLASH_SERALNUMBER_ADDR4);
	temp = ((uint32_t)FlashConfig.SeralNumber[16]<<24)+((uint32_t)FlashConfig.SeralNumber[17]<<16)+
					((uint32_t)FlashConfig.SeralNumber[18]<<8)+FlashConfig.SeralNumber[19];
	fmc_program(temp,FLASH_SERALNUMBER_ADDR5);
	//ip
	temp = ((uint32_t)FlashConfig.SeverIP[0]<<24)+((uint32_t)FlashConfig.SeverIP[1]<<16)+
					((uint32_t)FlashConfig.SeverIP[2]<<8)+FlashConfig.SeverIP[3];
	fmc_program(temp,FLASH_IP_ADDR1);
	temp = ((uint32_t)FlashConfig.SeverIP[4]<<24)+((uint32_t)FlashConfig.SeverIP[5]<<16)+
					((uint32_t)FlashConfig.SeverIP[6]<<8)+FlashConfig.SeverIP[7];
	fmc_program(temp,FLASH_IP_ADDR2);
	temp = ((uint32_t)FlashConfig.SeverIP[8]<<24)+((uint32_t)FlashConfig.SeverIP[9]<<16)+
					((uint32_t)FlashConfig.SeverIP[10]<<8)+FlashConfig.SeverIP[11];
	fmc_program(temp,FLASH_IP_ADDR3);
	temp = ((uint32_t)FlashConfig.SeverIP[12]<<24)+((uint32_t)FlashConfig.SeverIP[13]<<16)+
					((uint32_t)FlashConfig.SeverIP[14]<<8)+FlashConfig.SeverIP[15];
	fmc_program(temp,FLASH_IP_ADDR4);
	//PORT
	temp = ((uint32_t)FlashConfig.SeverPort[0]<<24)+((uint32_t)FlashConfig.SeverPort[1]<<16)+
					((uint32_t)FlashConfig.SeverPort[2]<<8)+FlashConfig.SeverPort[3];
	fmc_program(temp,FLASH_IP_ADDR1);
	temp = ((uint32_t)FlashConfig.SeverPort[4]<<8)+FlashConfig.SeverPort[5];
	fmc_program(temp,FLASH_IP_ADDR2);
	//域名
	temp = ((uint32_t)FlashConfig.DomainAddtion[0]<<24)+((uint32_t)FlashConfig.DomainAddtion[1]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[2]<<8)+FlashConfig.DomainAddtion[3];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR1);
	temp = ((uint32_t)FlashConfig.DomainAddtion[4]<<24)+((uint32_t)FlashConfig.DomainAddtion[5]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[6]<<8)+FlashConfig.DomainAddtion[7];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR2);
	temp = ((uint32_t)FlashConfig.DomainAddtion[8]<<24)+((uint32_t)FlashConfig.DomainAddtion[9]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[10]<<8)+FlashConfig.DomainAddtion[11];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR3);
	temp = ((uint32_t)FlashConfig.DomainAddtion[12]<<24)+((uint32_t)FlashConfig.DomainAddtion[13]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[14]<<8)+FlashConfig.DomainAddtion[15];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR4);
	temp = ((uint32_t)FlashConfig.DomainAddtion[16]<<24)+((uint32_t)FlashConfig.DomainAddtion[17]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[18]<<8)+FlashConfig.DomainAddtion[19];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR5);
	temp = ((uint32_t)FlashConfig.DomainAddtion[20]<<24)+((uint32_t)FlashConfig.DomainAddtion[21]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[22]<<8)+FlashConfig.DomainAddtion[23];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR6);
	temp = ((uint32_t)FlashConfig.DomainAddtion[24]<<24)+((uint32_t)FlashConfig.DomainAddtion[25]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[26]<<8)+FlashConfig.DomainAddtion[27];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR7);
	temp = ((uint32_t)FlashConfig.DomainAddtion[28]<<24)+((uint32_t)FlashConfig.DomainAddtion[29]<<16)+
					((uint32_t)FlashConfig.DomainAddtion[30]<<8)+FlashConfig.DomainAddtion[31];
	fmc_program(temp,FLASH_DOMAINADDTION_ADDR8);
	//连接时间
	temp = ((uint32_t)FlashConfig.ConnectTime[0]<<16)+((uint32_t)FlashConfig.ConnectTime[1]<<8)+FlashConfig.ConnectTime[2];
	fmc_program(temp,FLASH_CONNECTTIME_ADDR);
	//连接次数
	temp = (uint32_t)FlashConfig.ConnectCount;
	fmc_program(temp,FLASH_CONNECTCOUNT_ADDR);
}

void flash_updata_read_frame()
{
	uint32_t temp=0;
	
	temp = FMC_READ(FLASH_FRAME_ADDR);
	
	temp = FMC_READ(FLASH_PASSWORD_ADDR1);
	temp = FMC_READ(FLASH_PASSWORD_ADDR2);
	
	temp = FMC_READ(FLASH_COINSUM_ADDR);
	temp = FMC_READ(FLASH_CARDSUM_ADDR);
	
	temp = FMC_READ(FLASH_DEBUGMODE_ADDR);
	temp = FMC_READ(FLASH_DEVICETYP_ADDR);
	temp = FMC_READ(FLASH_4GMODE_ADDR);
	temp = FMC_READ(FLASH_DAMDELAY_ADDR);
	
	temp = FMC_READ(FLASH_SERALNUMBER_ADDR1);
	temp = FMC_READ(FLASH_SERALNUMBER_ADDR2);
	temp = FMC_READ(FLASH_SERALNUMBER_ADDR3);
	temp = FMC_READ(FLASH_SERALNUMBER_ADDR4);
	temp = FMC_READ(FLASH_SERALNUMBER_ADDR5);
	
	temp = FMC_READ(FLASH_IP_ADDR1);
	temp = FMC_READ(FLASH_IP_ADDR2);
	temp = FMC_READ(FLASH_IP_ADDR3);
	temp = FMC_READ(FLASH_IP_ADDR4);
	
	temp = FMC_READ(FLASH_PORT_ADDR1);
	temp = FMC_READ(FLASH_PORT_ADDR2);
	
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR1);
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR2);
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR3);
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR4);
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR5);
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR6);
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR7);
	temp = FMC_READ(FLASH_DOMAINADDTION_ADDR8);
	
	temp = FMC_READ(FLASH_CONNECTTIME_ADDR);
	temp = FMC_READ(FLASH_CONNECTCOUNT_ADDR);
}

