#include "ota.h"

/* calculate the number of page to be programmed/erased */
uint32_t PageNum2 = (FMC_OTADATA_END_ADDR - FMC_OTADATA_START_ADDR + 1) / FMC_PAGE_SIZE;

void fmc_erase_ota_pages(void)
{
	uint32_t EraseCounter;

	/* unlock the flash program/erase controller */
	fmc_unlock();

	/* clear all pending flags */
	fmc_flag_clear(FMC_FLAG_BANK0_END);
	fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
	fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
	
	/* erase the flash pages */
	for(EraseCounter = 0; EraseCounter < PageNum2; EraseCounter++)
	{
		fmc_page_erase(FMC_OTADATA_START_ADDR + (FMC_PAGE_SIZE * EraseCounter));
		fmc_flag_clear(FMC_FLAG_BANK0_END | FMC_FLAG_BANK0_WPERR | FMC_FLAG_BANK0_PGERR);
	}

	/* lock the main FMC after the erase operation */
	fmc_lock();
}

void ota_updata_write(uint32_t addr,uint8_t isJumpToNewApp)
{
	fmc_erase_ota_pages();
	if(addr == OTA_APP2_ADDR)
	{
		//写入跳转最新APP的位置
		fmc_program(OTA_APP2_ADDR,OTA_JUMP_ADDR);
	}
	else if(addr == OTA_APP3_ADDR)
	{
		fmc_program(OTA_APP3_ADDR,OTA_JUMP_ADDR);
	}
 
	if(isJumpToNewApp)
	{
		//程序是否已经跳转
		RemoteUpdataConfig.isJumpFlag = OTA_JUMPFLAG_VALUE;
		fmc_program(RemoteUpdataConfig.isJumpFlag,OTA_JUMPFLAG_ADDR);
	}
}


void fmc_erase_otaapp_pages(uint8_t appValue)
{
	uint32_t EraseCounter;
	uint32_t pageNum = 80;
	/* unlock the flash program/erase controller */
	fmc_unlock();
	fmc_flag_clear(FMC_FLAG_BANK0_END);
	fmc_flag_clear(FMC_FLAG_BANK0_WPERR);
	fmc_flag_clear(FMC_FLAG_BANK0_PGERR);
	
	/* erase the flash pages */
	for(EraseCounter = 0; EraseCounter < pageNum; EraseCounter++)
	{
		if(appValue == APP1)	fmc_page_erase(OTA_APP1_ADDR + (FMC_PAGE_SIZE * EraseCounter));
		else if(appValue == APP2)	fmc_page_erase(OTA_APP2_ADDR + (FMC_PAGE_SIZE * EraseCounter));
		else if(appValue == APP3)	fmc_page_erase(OTA_APP3_ADDR + (FMC_PAGE_SIZE * EraseCounter));
		else return;
		
		fmc_flag_clear(FMC_FLAG_BANK0_END | FMC_FLAG_BANK0_WPERR | FMC_FLAG_BANK0_PGERR);
	}

	/* lock the main FMC after the erase operation */
	fmc_lock();
}

void ota_updata_package(uint8_t appvalue,uint16_t packageId,uint8_t *buffer,uint16_t size)
{
	uint16_t i;
	uint32_t temp,Base_addr = 0;
	if(appvalue == APP1) Base_addr = OTA_APP1_ADDR;
	else if(appvalue == APP2) Base_addr = OTA_APP2_ADDR;
	else if(appvalue == APP3) Base_addr = OTA_APP3_ADDR;
	else {return;}
		
	for(i=0;i<size;i=i+4)
	{
		temp = ((uint32_t)buffer[i]<<24)|((uint32_t)buffer[i+1]<<16)|((uint32_t)buffer[i+2]<<8)|buffer[i+3];
		fmc_program(temp,Base_addr+0x04*(i/4));
	}
}

//uint8_t GenerateRemoteVersionCommand()
//{
//	uint8_t i,dataIndex=0;
//	
//	Module4GOutBuffer[dataIndex++] = '@';
//	Module4GOutBuffer[dataIndex++] = '@';
//	Module4GOutBuffer[dataIndex++] = '5';
//	Module4GOutBuffer[dataIndex++] = ';';
//	Module4GOutBuffer[dataIndex++] = Version1;
//	Module4GOutBuffer[dataIndex++] = ';';
//	Module4GOutBuffer[dataIndex++] = Version2;
//	Module4GOutBuffer[dataIndex++] = ';';
//	Module4GOutBuffer[dataIndex++] = Version3;
//	Module4GOutBuffer[dataIndex++] = ';';
//	Module4GOutBuffer[dataIndex++] = '#';
//	Module4GOutBuffer[dataIndex++] = '#';
//	return dataIndex;
//}

//uint8_t GenerateRemotePackageCommand()
//{
//	uint8_t i,dataIndex=0;
//	
//	Module4GOutBuffer[dataIndex++] = '@';
//	Module4GOutBuffer[dataIndex++] = '@';
//	Module4GOutBuffer[dataIndex++] = '5';
//	Module4GOutBuffer[dataIndex++] = ';';
//	Module4GOutBuffer[dataIndex++] = PackageId;	
//	Module4GOutBuffer[dataIndex++] = ';';
//	Module4GOutBuffer[dataIndex++] = PackageSum;
//	Module4GOutBuffer[dataIndex++] = ';';
//	Module4GOutBuffer[dataIndex++] = '#';
//	Module4GOutBuffer[dataIndex++] = '#';
//	return dataIndex;
//}

//uint8_t processRemoteUpdataData()
//{
//	uint8_t *pStart = (uint8_t *)&Module4GInBuffer[0];
//	uint8_t *pEnd;
//	
//	
//	
//	
//	
//	
//	
//	
//	
//	
//	
//	
//}



















