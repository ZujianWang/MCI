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
		temp = ((uint32_t)buffer[i+3]<<24)|((uint32_t)buffer[i+2]<<16)|((uint32_t)buffer[i+1]<<8)|buffer[i];
		fmc_program(temp,Base_addr+packageId*256+0x04*(i/4));//256bytes
	}
}

uint8_t GenerateRemoteStartCommand()
{
	uint8_t i,dataIndex=0;
	uint8_t serialnumberlen;
	if(FMC_READ(OTA_JUMP_ADDR) == OTA_APP2_ADDR)
	{
		PackageWriteApp = APP3;
	}
	else if(FMC_READ(OTA_JUMP_ADDR) == OTA_APP3_ADDR)
	{
		PackageWriteApp = APP2;
	}
	else
	{
		PackageWriteApp = APP2;
	}
	
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '5';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	if(PackageWriteApp == APP2)
	{
		MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"APP2",strlen("APP2"));
		dataIndex += strlen("APP2");
	}
	else
	{
		MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"APP3",strlen("APP3"));
		dataIndex += strlen("APP3");
	}
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",ucVersionValue[0]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",ucVersionValue[1]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",ucVersionValue[2]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	Module4GOutBuffer[dataIndex++] = '#';
	Module4GOutBuffer[dataIndex++] = '#';
	return dataIndex;
}

uint8_t GenerateRemotePackageCommand()
{
	uint8_t i,dataIndex=0;
	uint8_t serialnumberlen;
	
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '6';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	if(PackageWriteApp == APP2)
	{
		MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"APP2",strlen("APP2"));
		dataIndex += strlen("APP2");
	}
	else
	{
		MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"APP3",strlen("APP3"));
		dataIndex += strlen("APP3");
	}
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%03d",PackageId);
	dataIndex += 3;
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%03d",PackageSum);
	dataIndex += 3;
	Module4GOutBuffer[dataIndex++] = ';';
	Module4GOutBuffer[dataIndex++] = '#';
	Module4GOutBuffer[dataIndex++] = '#';
	return dataIndex;
}
uint8_t GenerateRemoteEndCommand()
{
	uint8_t i,dataIndex=0;
	uint8_t serialnumberlen;
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '@';
	Module4GOutBuffer[dataIndex++] = '7';
	Module4GOutBuffer[dataIndex++] = ';';
	for(serialnumberlen=0;serialnumberlen<20;serialnumberlen++)
	{
		if(runConfig.SerialNumber[serialnumberlen]<33||126<runConfig.SerialNumber[serialnumberlen])break;
	}
	MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],(uint8_t*)&runConfig.SerialNumber[0],serialnumberlen);
	dataIndex += serialnumberlen;
	Module4GOutBuffer[dataIndex++] = ';';
	if(PackageWriteApp == APP2)
	{
		MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"APP2",strlen("APP2"));
		dataIndex += strlen("APP2");
	}
	else
	{
		MemoryCopy((uint8_t*)&Module4GOutBuffer[dataIndex],"APP3",strlen("APP3"));
		dataIndex += strlen("APP3");
	}
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",RemoteVersion[0]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",RemoteVersion[1]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	sprintf((uint8_t *)&Module4GOutBuffer[dataIndex],"%02d",RemoteVersion[2]);
	dataIndex += 2;
	Module4GOutBuffer[dataIndex++] = ';';
	Module4GOutBuffer[dataIndex++] = '#';
	Module4GOutBuffer[dataIndex++] = '#';
	return dataIndex;
}

void GetRemoteVersionValue(uint8_t *buffer)
{
	uint8_t *pStart = (uint8_t *)&buffer[0];
	uint8_t *pEnd;
	RemoteVersion[0] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ";");
	pStart = pEnd+1;
	RemoteVersion[1] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ";");
	pStart = pEnd+1;
	RemoteVersion[2] = atoi(pStart);
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, ";");
	pStart = pEnd+1;
	PackageSum = atoi(pStart);
}

uint8_t processRemoteUpdataStart()
{
	uint8_t debugbuffer[16];
	uint8_t *pStart = (uint8_t *)&Module4GInBuffer[0];
	uint8_t *pEnd;
	MemorySet(debugbuffer,0,sizeof(debugbuffer));
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, "@");
	if(pEnd == NULL)
	{
#ifdef DEBUG_OTA
		printf("Wrong Remote Updata Start Response 1\r\n");
#endif	
		return FALSE;
	}			
	pStart = pEnd+1;
	if( *pStart == '@' && *(pStart+1) == '5')
	{
		pStart = pStart+1;
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "IsNew");
		if(pEnd == NULL)
		{
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, "NotNew");
			if(pEnd == NULL)
			{
#ifdef DEBUG_OTA
				printf("Wrong Remote Updata Start Response 1\r\n");
#endif	
				return FALSE;				
			}
			pStart = pEnd+1;
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, ";");
			pStart = pEnd+1;
			RemoteVersion[0] = atoi(pStart);
			pStart = pStart+3;
			RemoteVersion[1] = atoi(pStart);
			pStart = pStart+3;
			RemoteVersion[2] = atoi(pStart);
			pStart = pStart+3;
			PackageSum = atoi(pStart);
#ifdef DEBUG_MAIN			
			printf("RemoteVersion:%02d.%02d.%02d,PackageSum:%d\r\n",RemoteVersion[0],RemoteVersion[1],RemoteVersion[2],PackageSum);
#endif		
			if(PackageWriteApp == APP3)
			{
				fmc_erase_otaapp_pages(APP3);
#ifdef DEBUG_OTA			
			printf("Erase APP3\r\n");
#endif					
			}
			else if(PackageWriteApp == APP2)
			{
				fmc_erase_otaapp_pages(APP2);
#ifdef DEBUG_OTA			
			printf("Erase APP2\r\n");
#endif					
			}
			else
			{
#ifdef DEBUG_OTA			
			printf("Erase APP ERR\r\n");
#endif					
			}
			
			AddDataToQueue(Server_Remote_Updata,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
			return TRUE;
		}	
		else
		{
#ifdef DEBUG_OTA
			printf("This is latest Version\r\n");
#endif			
			return TRUE;
		}
	}	
	else
	{
#ifdef DEBUG_OTA
		printf("Wrong Remote Updata Start Response 2\r\n");
#endif	
		return FALSE;		
	}
}

uint16_t FindOtaDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint16_t currentDataLength,ui16CRCValue,crcValueIndex;
	uint16_t startIndex=bufferIndex;
	uint16_t currentIndex=bufferIndex;
	uint8_t isSourceByteCorrect=FALSE;
	uint16_t finalDataLength=0;
	
	currentDataLength=0;
	do 
	{
		startIndex=currentIndex;
		isSourceByteCorrect = (dataBuffer[startIndex] == OTA_HEADER1 && dataBuffer[startIndex+1] == OTA_HEADER2);

		if (isSourceByteCorrect)
		{
			currentDataLength = ((uint16_t)dataBuffer[startIndex + 2])<<8;
			//帧头长度+数据字节长度+数据长度（不包含校验位长度）
			currentDataLength += dataBuffer[startIndex + 3];
			crcValueIndex= startIndex + currentDataLength + 4;

			//长度不足，退出程序，继续等待
			if (bufferLength < crcValueIndex + 2)
			{
#ifdef DEBUG_OTA
				printf("OTA Len Error\r\n");
#endif					
				return 0;
			}

			ui16CRCValue = ((uint16_t)dataBuffer[crcValueIndex]) << 8;
			ui16CRCValue += dataBuffer[crcValueIndex+1];
//			printf("currentDataLength:%04x\r\n",currentDataLength);
//			printf("ui16CRCValue:%04x\r\n",ui16CRCValue);
//			ui16CRCValue = CalculateCRCforCCITT(&dataBuffer[startIndex+4],0,currentDataLength,SEED_CCITT);
//			printf("ui16CRCValue:%04x\r\n",ui16CRCValue);
//			
			
			if(CheckCRCforCCITT(ui16CRCValue,&dataBuffer[startIndex+4],0,currentDataLength))
			{
				*ui16CurrentBufferHeadIndex=startIndex;
				//协议长度等于上述长度加上校验字节长度
        finalDataLength=currentDataLength+2;
				return finalDataLength;
			}
			else
			{
#ifdef DEBUG_OTA
		printf("OTA Check Crc Error\r\n");
#endif				
				return 0;
			}
			currentIndex+=currentDataLength+2;
		}
		else
		{
			//帧头错误，不做后续处理	
		}
		currentIndex+=1;
	} while (currentIndex<bufferLength);	
	return finalDataLength;
}

uint8_t processRemoteUpdataData()
{
	uint8_t proccessStatus=FALSE;
	uint16_t currentDataLength,ui16CurrentBufferHeadIndex=0;
	uint16_t temp_PackageId,temp_PackageSum;
	uint16_t CrcValue=0;
	
	currentDataLength=FindOtaDataHead((uint8_t *)&Module4GInBuffer,0,Module4GInBufferPoint.QueueLen,(uint16_t *)&ui16CurrentBufferHeadIndex);
	
	if(currentDataLength > 0)
	{
		temp_PackageId = (uint16_t)(Module4GInBuffer[ui16CurrentBufferHeadIndex+4]<<8) + Module4GInBuffer[ui16CurrentBufferHeadIndex+5];
		temp_PackageSum = (uint16_t)(Module4GInBuffer[ui16CurrentBufferHeadIndex+6]<<8) + Module4GInBuffer[ui16CurrentBufferHeadIndex+7];
		PackageSize = (uint16_t)(Module4GInBuffer[ui16CurrentBufferHeadIndex+8]<<8) + Module4GInBuffer[ui16CurrentBufferHeadIndex+9];
		if((temp_PackageId == PackageId)&&(temp_PackageSum == PackageSum))
		{
			if((PackageSize == 256)||(temp_PackageId == temp_PackageSum-1))
			{
				MemorySet(OTABuffer,0,sizeof(OTABuffer));
				MemoryCopy(OTABuffer,&Module4GInBuffer[ui16CurrentBufferHeadIndex+10],PackageSize);
				CrcValue = (uint16_t)(Module4GInBuffer[ui16CurrentBufferHeadIndex+PackageSize+10]<<8) + Module4GInBuffer[ui16CurrentBufferHeadIndex+PackageSize+11];
				if(CheckCRCforCCITT(CrcValue,OTABuffer,0,PackageSize))
				{
					ota_updata_package(PackageWriteApp,PackageId,OTABuffer,PackageSize);
					if(PackageId == PackageSum-1)
					{
						AddDataToQueue(Server_Remote_End,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
						RemoteUpdataFlag = TRUE;
#ifdef DEBUG_MAIN
						printf("Package:%d/%d Success,Remote Updata Data Success\r\n",PackageId+1,PackageSum);
#endif					
					}
					else
					{
#ifdef DEBUG_MAIN
						printf("Package:%d/%d Success,Wait Next Package\r\n",PackageId+1,PackageSum);
#endif							
						PackageId++;
						if(PackageId >= PackageSum) PackageId = PackageSum;
						AddDataToQueue(Server_Remote_Updata,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
					}
					return TRUE;
				}
				else
				{
#ifdef DEBUG_OTA
					printf("Remote Updata Package Check Error\r\n");
#endif	
					return FALSE;					
				}
			}
			else
			{
#ifdef DEBUG_OTA
				printf("Remote Updata PackageSize Error\r\n");
#endif	
				return FALSE;					
			}
		}
		else
		{
#ifdef DEBUG_OTA
			printf("Remote Updata PackageId/PackageSum Error\r\n");
#endif	
			return FALSE;	
		}
	}
	else
	{
#ifdef DEBUG_OTA
		printf("Wrong Remote Updata Data\r\n");
#endif	
		return FALSE;		
	}
}
uint8_t Old()
{
	uint16_t crcValue;
	uint8_t *pStart = (uint8_t *)&Module4GInBuffer[0];
	uint8_t *pEnd;
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, "@");
	if(pEnd == NULL)
	{
#ifdef DEBUG_OTA
		printf("Wrong Remote Updata Data Response 1\r\n");
#endif	
		return FALSE;
	}	
	pStart = pEnd+1;
	if( *pStart == '@' && *(pStart+1) == '6')
	{
		pStart = pStart+2;
		if( *pStart == PackageId && *(pStart+2) == PackageSum)
		{
			pStart = pStart+4;
			pEnd = (uint8_t*)strstr((uint8_t*)pStart, ";");
			if(pEnd == NULL)
			{
#ifdef DEBUG_OTA
				printf("Wrong Remote Updata Data Response 3\r\n");
#endif	
				return FALSE;
			}	
			PackageSize = pEnd - pStart-1;
			if(((PackageSize == 256)&&(PackageId != PackageSum))||(PackageId == PackageSum))
			{
				uint16_t i=0;
				MemorySet(OTABuffer,0,sizeof(OTABuffer));
				MemoryCopy(OTABuffer,pStart,PackageSize);
				RequestData(5000);
				printf("PackageData:");
				for(i=0;i<PackageSize;i++)
				{
					if(i%15 == 0)
						printf("\r\n");
					printf("%02x ",OTABuffer[i]);
				}
				printf("\r\n");
				pStart = pEnd;
				crcValue = (uint16_t)(*(pStart+1)<<8)|(*(pStart+2));
				if(CheckCRCforCCITT(crcValue,OTABuffer,0,PackageSize))
				{
					ota_updata_package(PackageWriteApp,PackageId,OTABuffer,PackageSize);
					if(PackageId == PackageSum)
					{
						AddDataToQueue(Server_Remote_End,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
#ifdef DEBUG_OTA
						printf("Package:%d Success,Remote Updata Data Success\r\n",PackageId);
#endif					
					}
					else
					{
						PackageId++;
						AddDataToQueue(Server_Remote_Updata,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
#ifdef DEBUG_OTA
						printf("Package:%d Success,Wait Next Package\r\n",PackageId);
#endif				
					}
					return TRUE;
				}
				else
				{
#ifdef DEBUG_OTA
					printf("Package:%d Check CRC Err\r\n",PackageId);
#endif	
					return FALSE;						
				}
			}
			else
			{
#ifdef DEBUG_OTA
				printf("Package:%d Len ERR\r\n",PackageId);
#endif	
				return FALSE;					
			}
		}
		else
		{
#ifdef DEBUG_OTA
			printf("PackageId ERR\r\n");
#endif	
			return FALSE;	
		}
	}
	else
	{
#ifdef DEBUG_OTA
		printf("Wrong Remote Updata Data Response 2\r\n");
#endif	
		return FALSE;		
	}	
}

uint8_t processRemoteUpdataEnd()
{
	uint8_t *pStart = (uint8_t *)&Module4GInBuffer[0];
	uint8_t *pEnd;
	pEnd = (uint8_t*)strstr((uint8_t*)pStart, "@");
	if(pEnd == NULL)
	{
#ifdef DEBUG_OTA
		printf("Wrong Remote Updata End Response 1\r\n");
#endif	
		return FALSE;
	}			
	pStart = pEnd+1;
	if( *pStart == '@' && *(pStart+1) == '7')
	{
		pEnd = (uint8_t*)strstr((uint8_t*)pStart, "SUC");
		if(pEnd == NULL)
		{
#ifdef DEBUG_OTA
			printf("Remote Updata End Failed\r\n");
#endif	
			return FALSE;
		}	
		else		
		{
#ifdef DEBUG_OTA
			printf("MCI Remote Updata End Success\r\n");	
#endif
			if(PackageWriteApp == APP2)
			{
				ota_updata_write(OTA_APP2_ADDR,FALSE);
			}
			else if(PackageWriteApp == APP3)
			{
				ota_updata_write(OTA_APP3_ADDR,FALSE);
			}
			else
			{
#ifdef DEBUG_OTA
				printf("Updata Addr Failed\r\n");	
#endif				
			}
			PackageWriteApp = 0;
			PackageId = 0;
			PackageSize = 0;
			PackageSum = 0;
			return TRUE;
		}	
	}
	else
	{
#ifdef DEBUG_OTA
		printf("Wrong Remote Updata End Response 2\r\n");
#endif	
		return FALSE;		
	}	
}















