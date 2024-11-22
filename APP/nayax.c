#include "nayax.h"

uint8_t CheckParameterFlag(uint16_t flag)
{
	return flag==PARAMETER_INI_FLAG;
}

uint8_t CheckParametersValid(uint16_t *data,uint16_t length,uint8_t isCheckCRC)
{
//	if (ucIsToResetParameter)
//	{
//		return FALSE;
//	}
//	if(CheckParameterFlag((uint16_t)(*data)))
//	{
//		if (isCheckCRC)
//		{
//			uint16_t crcValue=*(data+length-1);
//			return (CheckCRCValue(crcValue,data,length-1)==TRUE);
//		}
//		else
//		{
//			return TRUE;	
//		}
//	}
//	else
//	{
//		return FALSE;
//	}	
}

void SetDefaultLayoutScreen()
{
	if (nayaxConfig.ucLayoutID==1)
	{
		//2.00;%c 5 min;VAC;AIR;3.00;%c 6 min
		nayaxConfig.ucLayoutTitle[0]=16;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],"Select Air / Vac",16);
		nayaxConfig.ucLayoutZoneText[0][0][0]=3;
		nayaxConfig.ucLayoutZoneText[0][1][0]=4;
		nayaxConfig.ucLayoutZoneText[0][2][0]=5;
		nayaxConfig.ucLayoutZoneText[1][0][0]=3;
		nayaxConfig.ucLayoutZoneText[1][1][0]=4;
		nayaxConfig.ucLayoutZoneText[1][2][0]=5;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],"VAC",3);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][1][1],"2.00",4);//2.00
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][2][1],"5 min",5);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],"AIR",3);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][1][1],"3.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][2][1],"6 min",5);

		nayaxConfig.Price[0]=200;//200
		nayaxConfig.Price[1]=300;//300

	}
	else if (nayaxConfig.ucLayoutID==2)
	{
		//2.00;%c 5 min;3.00;%c 6 min
		nayaxConfig.ucLayoutTitle[0]=16;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],"Select Air / Vac",16);
		nayaxConfig.ucLayoutZoneText[0][0][0]=4;
		nayaxConfig.ucLayoutZoneText[0][1][0]=5;
		nayaxConfig.ucLayoutZoneText[1][0][0]=4;
		nayaxConfig.ucLayoutZoneText[1][1][0]=5;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],"2.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][1][1],"5 min",5);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],"3.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][1][1],"6 min",5);

		nayaxConfig.Price[0]=200;
		nayaxConfig.Price[1]=300;
	}
	else if (nayaxConfig.ucLayoutID==3)
	{
		//2.00;3.00;4.00;5.00
		nayaxConfig.ucLayoutTitle[0]=16;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],"Select Air / Vac",16);
		nayaxConfig.ucLayoutZoneText[0][0][0]=4;
		nayaxConfig.ucLayoutZoneText[1][0][0]=4;
		nayaxConfig.ucLayoutZoneText[2][0][0]=4;
		nayaxConfig.ucLayoutZoneText[3][0][0]=4;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],"2.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],"3.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[2][0][1],"4.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[3][0][1],"5.00",4);

		nayaxConfig.Price[0]=200;
		nayaxConfig.Price[1]=300;
		nayaxConfig.Price[2]=400;
		nayaxConfig.Price[3]=500;
	}
	else if (nayaxConfig.ucLayoutID==4)
	{
		//2.00;%c 5 min;3.00;%c 6 min;4.00;%c 7 min;5.00;%c 8 min;
		nayaxConfig.ucLayoutTitle[0]=6;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],"Select",6);
		nayaxConfig.ucLayoutZoneText[0][0][0]=4;
		nayaxConfig.ucLayoutZoneText[0][1][0]=5;
		nayaxConfig.ucLayoutZoneText[1][0][0]=4;
		nayaxConfig.ucLayoutZoneText[1][1][0]=5;
		nayaxConfig.ucLayoutZoneText[2][0][0]=4;
		nayaxConfig.ucLayoutZoneText[2][1][0]=5;
		nayaxConfig.ucLayoutZoneText[3][0][0]=4;
		nayaxConfig.ucLayoutZoneText[3][1][0]=5;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],"2.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][1][1],"5 min",5);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],"3.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][1][1],"6 min",5);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[2][0][1],"4.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[2][1][1],"7 min",5);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[3][0][1],"5.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[3][1][1],"8 min",5);
		nayaxConfig.Price[0]=200;
		nayaxConfig.Price[1]=300;
		nayaxConfig.Price[2]=400;
		nayaxConfig.Price[3]=500;
	}
	else if (nayaxConfig.ucLayoutID==5)
	{
		//2.00;3.00;4.00;5.00
		nayaxConfig.ucLayoutTitle[0]=6;
		nayaxConfig.ucLayoutZoneText[0][0][0]=4;
		nayaxConfig.ucLayoutZoneText[1][0][0]=4;
		nayaxConfig.ucLayoutZoneText[2][0][0]=4;
		nayaxConfig.ucLayoutZoneText[3][0][0]=4;
		nayaxConfig.ucLayoutZoneText[4][0][0]=4;
		nayaxConfig.ucLayoutZoneText[5][0][0]=4;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],"Select",6);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],"1.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],"2.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[2][0][1],"3.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[3][0][1],"4.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[4][0][1],"5.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[5][0][1],"6.00",4);
		nayaxConfig.Price[0]=100;
		nayaxConfig.Price[1]=200;
		nayaxConfig.Price[2]=300;
		nayaxConfig.Price[3]=400;
		nayaxConfig.Price[4]=500;
		nayaxConfig.Price[5]=600;
	}
	else
	{
		//Bay1;1.00;Bay2;2.00;Bay3;3.00;Bay4;4.00;Bay5;5.00;Bay6;6.00
		nayaxConfig.ucLayoutTitle[0]=6;
		nayaxConfig.ucLayoutZoneText[0][0][0]=4;
		nayaxConfig.ucLayoutZoneText[0][1][0]=4;
		nayaxConfig.ucLayoutZoneText[1][0][0]=4;
		nayaxConfig.ucLayoutZoneText[1][1][0]=4;
		nayaxConfig.ucLayoutZoneText[2][0][0]=4;
		nayaxConfig.ucLayoutZoneText[2][1][0]=4;
		nayaxConfig.ucLayoutZoneText[3][0][0]=4;
		nayaxConfig.ucLayoutZoneText[3][1][0]=4;
		nayaxConfig.ucLayoutZoneText[4][0][0]=4;
		nayaxConfig.ucLayoutZoneText[4][1][0]=4;
		nayaxConfig.ucLayoutZoneText[5][0][0]=4;
		nayaxConfig.ucLayoutZoneText[5][1][0]=4;
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutTitle[1],"Select",6);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][0][1],"Bay1",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[0][1][1],"1.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][0][1],"Bay2",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[1][1][1],"2.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[2][0][1],"Bay3",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[2][1][1],"3.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[3][0][1],"Bay4",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[3][1][1],"4.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[4][0][1],"Bay5",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[4][1][1],"5.00",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[5][0][1],"Bay6",4);
		MemoryCopy((uint8_t *)&nayaxConfig.ucLayoutZoneText[5][1][1],"6.00",4);
		nayaxConfig.Price[0]=100;
		nayaxConfig.Price[1]=200;
		nayaxConfig.Price[2]=300;
		nayaxConfig.Price[3]=400;
		nayaxConfig.Price[4]=500;
		nayaxConfig.Price[5]=600;
	}

}

void putsNayaxSetting()
{
	uint8_t i=0;
	printf("\r\n");
	StartBar("Nayax Setting");
	RequestData(10000);
	printf("price:");
	for(i=0;i<6;i++)
	{
		printf("%d ",nayaxConfig.Price[i]);
	}
	printf("\r\nLayoutID:%d\r\n",nayaxConfig.ucLayoutID);
	printf("ButtonCount:%d\r\n",nayaxConfig.ucButtonCount);
	printf("bottn:");
	for(i=0;i<nayaxConfig.ucButtonCount;i++)
	{
		printf("%d ",nayaxConfig.ucButtonID[i]);
	}
	printf("\r\n");
	RequestData(10000);
	printf("title:%d %s\r\n",nayaxConfig.ucLayoutTitle[0],&nayaxConfig.ucLayoutTitle[1]);
	if(nayaxConfig.ucLayoutID==1)
	{
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][0][0],&nayaxConfig.ucLayoutZoneText[0][0][1],
			nayaxConfig.ucLayoutZoneText[1][0][0],&nayaxConfig.ucLayoutZoneText[1][0][1]);
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][1][0],&nayaxConfig.ucLayoutZoneText[0][1][1],
			nayaxConfig.ucLayoutZoneText[1][1][0],&nayaxConfig.ucLayoutZoneText[1][1][1]);
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][2][0],&nayaxConfig.ucLayoutZoneText[0][2][1],
			nayaxConfig.ucLayoutZoneText[1][2][0],&nayaxConfig.ucLayoutZoneText[1][2][1]);
	}
	else if(nayaxConfig.ucLayoutID==2)
	{
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][0][0],&nayaxConfig.ucLayoutZoneText[0][0][1],
			nayaxConfig.ucLayoutZoneText[1][0][0],&nayaxConfig.ucLayoutZoneText[1][0][1]);
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][1][0],&nayaxConfig.ucLayoutZoneText[0][1][1],
			nayaxConfig.ucLayoutZoneText[1][1][0],&nayaxConfig.ucLayoutZoneText[1][1][1]);
	}
	else if(nayaxConfig.ucLayoutID==3)
	{
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][0][0],&nayaxConfig.ucLayoutZoneText[0][0][1],
			nayaxConfig.ucLayoutZoneText[1][0][0],&nayaxConfig.ucLayoutZoneText[1][0][1]);
		printf("------------------------\r\n");
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[2][0][0],&nayaxConfig.ucLayoutZoneText[2][0][1],
			nayaxConfig.ucLayoutZoneText[3][0][0],&nayaxConfig.ucLayoutZoneText[3][0][1]);
	}
	else if(nayaxConfig.ucLayoutID==4)
	{
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][0][0],&nayaxConfig.ucLayoutZoneText[0][0][1],
			nayaxConfig.ucLayoutZoneText[1][0][0],&nayaxConfig.ucLayoutZoneText[1][0][1]);
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][1][0],&nayaxConfig.ucLayoutZoneText[0][1][1],
			nayaxConfig.ucLayoutZoneText[1][1][0],&nayaxConfig.ucLayoutZoneText[1][1][1]);
		printf("------------------------\r\n");
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[2][0][0],&nayaxConfig.ucLayoutZoneText[2][0][1],
			nayaxConfig.ucLayoutZoneText[3][0][0],&nayaxConfig.ucLayoutZoneText[3][0][1]);
		printf("%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[2][1][0],&nayaxConfig.ucLayoutZoneText[2][1][1],
			nayaxConfig.ucLayoutZoneText[3][1][0],&nayaxConfig.ucLayoutZoneText[3][1][1]);
	}
	else if(nayaxConfig.ucLayoutID==5)
	{
		printf("%d %s\t|\t%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][0][0],&nayaxConfig.ucLayoutZoneText[0][0][1],
			nayaxConfig.ucLayoutZoneText[1][0][0],&nayaxConfig.ucLayoutZoneText[1][0][1],
			nayaxConfig.ucLayoutZoneText[2][0][0],&nayaxConfig.ucLayoutZoneText[2][0][1]);
		printf("---------------------------------------\r\n");
		printf("%d %s\t|\t%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[3][0][0],&nayaxConfig.ucLayoutZoneText[3][0][1],
			nayaxConfig.ucLayoutZoneText[4][0][0],&nayaxConfig.ucLayoutZoneText[4][0][1],
			nayaxConfig.ucLayoutZoneText[5][0][0],&nayaxConfig.ucLayoutZoneText[5][0][1]);
	}
	else
	{
		printf("%d %s\t|\t%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][0][0],&nayaxConfig.ucLayoutZoneText[0][0][1],
			nayaxConfig.ucLayoutZoneText[1][0][0],&nayaxConfig.ucLayoutZoneText[1][0][1],
			nayaxConfig.ucLayoutZoneText[2][0][0],&nayaxConfig.ucLayoutZoneText[2][0][1]);
		printf("%d %s\t|\t%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[0][1][0],&nayaxConfig.ucLayoutZoneText[0][1][1],
			nayaxConfig.ucLayoutZoneText[1][1][0],&nayaxConfig.ucLayoutZoneText[1][1][1],
			nayaxConfig.ucLayoutZoneText[2][1][0],&nayaxConfig.ucLayoutZoneText[2][1][1]);
		printf("---------------------------------------\r\n");
		printf("%d %s\t|\t%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[3][0][0],&nayaxConfig.ucLayoutZoneText[3][0][1],
			nayaxConfig.ucLayoutZoneText[4][0][0],&nayaxConfig.ucLayoutZoneText[4][0][1],
			nayaxConfig.ucLayoutZoneText[5][0][0],&nayaxConfig.ucLayoutZoneText[5][0][1]);
		printf("%d %s\t|\t%d %s\t|\t%d %s\r\n",nayaxConfig.ucLayoutZoneText[3][1][0],&nayaxConfig.ucLayoutZoneText[3][1][1],
			nayaxConfig.ucLayoutZoneText[4][1][0],&nayaxConfig.ucLayoutZoneText[4][1][1],
			nayaxConfig.ucLayoutZoneText[5][1][0],&nayaxConfig.ucLayoutZoneText[5][1][1]);
	}
	RequestData(10000);
	EndBar();
	printf("\r\n");
}

uint8_t ReadNayaxConfig()
{
	uint8_t i=0;
//	uint16_t length=NayaxConfigLen;
//	if (CheckParametersValid((uint16_t *)&nayaxConfig,length,TRUE)==FALSE)
//	{
//		ReadFlashData(NAYAXCONFIG_FLASH_ADR,(uint8_t *)&nayaxConfig,NAYAX_CONFIG_SIZE);
//		if (CheckParametersValid((uint16_t *)&nayaxConfig, length,TRUE)==FALSE)
//		{
	for(i=0;i<sizeof(nayaxConfig.Price);i++)
	{
		nayaxConfig.Price[i]=100;
	}
	nayaxConfig.ucIsVPOS=2;
	nayaxConfig.ucButtonCount=4;
	nayaxConfig.ucButtonID[0]=100;
	nayaxConfig.ucButtonID[1]=101;
	nayaxConfig.ucButtonID[2]=102;
	nayaxConfig.ucButtonID[3]=103;
	
	MemorySet((uint8_t *)&nayaxConfig.ucLayoutTitle[1],0x0,sizeof(nayaxConfig.ucLayoutTitle));
	MemorySet((uint8_t *)&nayaxConfig.ucLayoutZoneText,0x0,36);
	nayaxConfig.ucLayoutID=NAYAX_DEFAULT_LAYOUT;
	nayaxConfig.NayaxConfigFrame = FMC_READ(NAYAX_CONFIG_FRAME_ADDR);
	if(nayaxConfig.NayaxConfigFrame == FLASH_FRAME_VALUE) 
	{
#ifdef DEBUG_MAIN
		printf("Read Nayax Layout From Flash\r\n");
#endif	
		flash_read_nayax_config();
	}
	else	
	{
#ifdef DEBUG_MAIN
		printf("Reset Nayax Layout\r\n");
#endif
		SetDefaultLayoutScreen();
		flash_update_nayax_config();
	}
//	return FALSE;
//		}
//	}	
#ifdef DEBUG_MAIN
	if(runConfig.DeviceType == NAYAX)
	{
		putsNayaxSetting();
	}
#endif	
		
	return TRUE;
}

void ResetNayaxUnit()
{
	ucTelevendCommandWaitIndex = 0;
	ucNayaxWaitLabel = NAYAX_IDLE;
	ucNayaxResponseBytesCount=11;
	ucIsFoundReset=FALSE;
	
	ucNayaxDeviceSourceHigh=0x01;
	ucNayaxDeviceSourceLow=0x30;
	ucNayaxAmitSourceHigh=0x00;
	ucNayaxAmitSourceLow=0x31;
	ucNayaxResponseID=0;
	ucResponseFunctionCode=0;
	ucResponseMDBCode=0;
	ucNayaxCommunicationID=0;
	
	ucIsSendPriceMessage=FALSE;
	ucNayaxSendCoinStatus=0;
	ucCoinNayaxID=0;
	ucNayaxCoinInterval=0;
	ucNayaxAfterCoinDelay=0;
	
	NayaxBottonID = 0;
	
	if(ucNayaxWaitLabel!=NAYAX_WAIT_RESET)
	{
		ucNayaxWaitLabel=NAYAX_WAIT_RESET;
#ifdef DEBUG_TELEVEND
		printf("Wait For Reset\r\n");
#endif
	}	
	ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[NAYAX_WAIT_RESET];
	ui16TCROverTimeIndex=0;
	
	if(ucCoinValidatorStatus == DISABLE_COIN_VALIDATOR)
	{
		ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
	}
	//结束交易指示灯--灭
	ADBLUE_LED_OFF;
	//故障指示灯亮
	TELEVEND_LED_ON;	
}

uint8_t RefreshAdblueWaitBeginStatus(uint8_t resposneID)
{
//20241115 取消投币通过paytef/nayax上传，改为使用4G上传
/*	
#ifdef DEBUG_TELEVEND
	printf("SendCoinDataBufferQueueLen:%d\r\n",SendCoinDataBufferPoint.QueueLen);
#endif
	
	if (ucNayaxSendCoinStatus==0)
	{
		//读卡器复位，要检查并发送当前累计的总投币值
		if (SendCoinDataBufferPoint.QueueLen>0)
		{
#ifdef DEBUG_TELEVEND
			printf("Q\r\n");
#endif
			ucNayaxSendCoinStatus=1;		
		}
//		else if(nayaxConfig.ui16CoinSum>0 && nayaxConfig.ui16CoinSumFlag==COIN_SUM_FLAG)
//		{
//			printf("S\r\n");
//			ucNayaxSendCoinStatus=2;
//		}
	}
	//投币输出脉冲与读卡器状态无关，增加投币累加值
	if(ucNayaxSendCoinStatus>0 && ucNayaxSendCoinStatus<10)	
	{
    ucTelevendCommandWaitIndex=0;
		//两个投币上传nayax的过程增加延时间隔
		if (ucNayaxCoinInterval>=NAYAX_COIN_INTERNAL||ucNayaxAfterCoinDelay<5)
		{
#ifdef DEBUG_TELEVEND
			printf("Read to send coin\r\n");
#endif
			ucNayaxCoinInterval=0;
			ucNayaxAfterCoinDelay=NAYAX_COIN_INTERNAL;
			return NAYAX_SEND_COIN_REQUEST;
		}
		else
		{
			ucNayaxCoinInterval++;
      return NAYAX_SEND_ALIVE;
		}
	}
	else if(ucNayaxSendCoinStatus>10 && ucNayaxSendCoinStatus<20)	
	{
		if (resposneID==ucCoinNayaxID)
		{
			if (ucNayaxSendCoinStatus==11)
			{
				uint8_t tail=SendCoinDataBufferPoint.Tail;
				SendCoinDataBufferPoint.Head++;
				SendCoinDataBufferPoint.QueueLen--;
				if (SendCoinDataBufferPoint.Head==tail)
				{
#ifdef DEBUG_TELEVEND
					printf("clear coin buffer\r\n");
#endif					
					ClearQueue((typQueuePoint *)&SendCoinDataBufferPoint);
				}
				else
				{
#ifdef DEBUG_TELEVEND
					printf("Coin buffer length: %d\r\n",SendCoinDataBufferPoint.QueueLen);
#endif							
				}
			}
//			else if (ucNayaxSendCoinStatus==12)
//			{
//				uint16 coinValue=ui16CashValue/10;
//				if (nayaxConfig.ui16CoinSum>coinValue)
//				{
//					nayaxConfig.ui16CoinSum-=coinValue;
//					uint8_t ucString[6];
//					printf("Coin sum= ");
//					sprintf((char *)&ucString[0],"%05.1f",nayaxConfig.ui16CoinSum/10.0f);
//					ucString[5]=0;
//					printf("\r\n");
//				}
//				else
//				{
//					nayaxConfig.ui16CoinSum=0;
//					printf("Coin sum=0\r\n");
//				}
//				ui16CashValue=0;
//			}
		}
		ucNayaxSendCoinStatus=0;
		return NAYAX_SEND_ALIVE;
	}
	else
*/		
	{
		if (ucNayaxAfterCoinDelay>0)
		{
			ucNayaxAfterCoinDelay--;
		}
		ucTelevendCommandWaitIndex=0;
		return NAYAX_SEND_ALIVE;
	}
}

uint16_t GenerateNayaxCommand(uint8_t *defaultCommand,uint8_t length,uint8_t id)
{
	MemoryCopy((uint8_t *)&TelevendOutBuffer[0],(uint8_t *)&defaultCommand[0],length);
	TelevendOutBuffer[NAYAX_PACKAGE_ID_INDEX]=id;
	TelevendOutBuffer[NAYAX_SOURCE_INDEX]=ucNayaxDeviceSourceHigh;
	TelevendOutBuffer[NAYAX_SOURCE_LSB_INDEX]=ucNayaxDeviceSourceLow;
	TelevendOutBuffer[NAYAX_DEST_INDEX]=ucNayaxAmitSourceHigh;
	TelevendOutBuffer[NAYAX_DEST_LSB_INDEX]=ucNayaxAmitSourceLow;
	return length;
}

uint16_t GenerateNayaxInfoCommand()
{
	MemoryCopy((uint8_t *)&TelevendOutBuffer[0],(uint8_t *)&ucDefaultFirmwareInfoBytes[0],sizeof(ucDefaultFirmwareInfoBytes));
	TelevendOutBuffer[NAYAX_PACKAGE_ID_INDEX]=ucNayaxCommunicationID;
	//在FirmwareInfo中发送MCI信息
	//Model
	MemorySet((uint8_t *)&TelevendOutBuffer[NAYAX_MODEL_INDEX],0x20,20);
	TelevendOutBuffer[NAYAX_MODEL_INDEX]=nayaxConfig.ucLayoutID+0x30;
	TelevendOutBuffer[NAYAX_MODEL_INDEX+1]='_';
	TelevendOutBuffer[NAYAX_MODEL_INDEX+2]=nayaxConfig.ucIsVPOS+0x30;
	//SerialNumber
	MemorySet((uint8_t *)&TelevendOutBuffer[NAYAX_SN_INDEX],0x20,20);
	MemoryCopy((uint8_t *)&TelevendOutBuffer[NAYAX_SN_INDEX],(uint8_t *)&runConfig.SerialNumber,(sizeof(runConfig.SerialNumber)-1));
	//Version
	MemorySet((uint8_t *)&TelevendOutBuffer[NAYAX_VERSION_INDEX],0x20,5);
	MemoryCopy((uint8_t *)&TelevendOutBuffer[NAYAX_VERSION_INDEX],(uint8_t *)&MCI2_MasterMCU_Version,sizeof(MCI2_MasterMCU_Version));
	return sizeof(ucDefaultFirmwareInfoBytes);
}

uint16_t GenerateNayaxLayoutCommand(uint8_t id)
{
	uint8_t i=0,j=0,k=0;
	uint8_t layout,zoneCount,textCount;
	//Length(2),Option(1:00),ID(1:0~255),Source(2),Dest(2),Code(1),Data(n),CRC(2)
	TelevendOutBuffer[NAYAX_OPTION_INDEX]=0x01;
	TelevendOutBuffer[NAYAX_PACKAGE_ID_INDEX]=id;
	TelevendOutBuffer[NAYAX_SOURCE_INDEX]=ucNayaxDeviceSourceHigh;
	TelevendOutBuffer[NAYAX_SOURCE_LSB_INDEX]=ucNayaxDeviceSourceLow;
	TelevendOutBuffer[NAYAX_DEST_INDEX]=ucNayaxAmitSourceHigh;
	TelevendOutBuffer[NAYAX_DEST_LSB_INDEX]=ucNayaxAmitSourceLow;
	TelevendOutBuffer[NAYAX_FUNCTION_CODE_INDEX]=0x14;
	
	i=NAYAX_FUNCTION_CODE_INDEX+1;
	//LayoutID
	TelevendOutBuffer[i++]=0x01;
	TelevendOutBuffer[i++]=0x02;
	TelevendOutBuffer[i++]=nayaxConfig.ucLayoutID;
	TelevendOutBuffer[i++]=0x00;
	//标题
	TelevendOutBuffer[i++]=0x02;
	TelevendOutBuffer[i++]=nayaxConfig.ucLayoutTitle[0]+2;
	TelevendOutBuffer[i++]=0x00;
	TelevendOutBuffer[i++]=0x00;
	MemoryCopy((uint8_t *)&TelevendOutBuffer[i],(uint8_t *)&nayaxConfig.ucLayoutTitle[1],nayaxConfig.ucLayoutTitle[0]);
	i+=nayaxConfig.ucLayoutTitle[0];

	layout=nayaxConfig.ucLayoutID-1;
	zoneCount=ucLayoutDesign[layout][0];//控件数
	textCount=ucLayoutDesign[layout][1];//控件内文本个数
	for(j=0;j<zoneCount;j++)
	{
		for(k=0;k<textCount;k++)
		{
			TelevendOutBuffer[i++]=0x02;
			TelevendOutBuffer[i++]=nayaxConfig.ucLayoutZoneText[j][k][0]+2;
			TelevendOutBuffer[i++]=j+1;
			TelevendOutBuffer[i++]=k;
			MemoryCopy((uint8_t *)&TelevendOutBuffer[i],(uint8_t *)&nayaxConfig.ucLayoutZoneText[j][k][1],nayaxConfig.ucLayoutZoneText[j][k][0]);
			i+=nayaxConfig.ucLayoutZoneText[j][k][0];
		}
	}
	for(j=0;j<nayaxConfig.ucButtonCount;j++)
	{
		TelevendOutBuffer[i++]=0x03;
		TelevendOutBuffer[i++]=0x01;
		TelevendOutBuffer[i++]=nayaxConfig.ucButtonID[j];
	}

	TelevendOutBuffer[1]=(uint8_t)(i>>8);
	TelevendOutBuffer[0]=(uint8_t)i;
	//校验
	TelevendOutBuffer[i++]=0;
	TelevendOutBuffer[i++]=0;
	return i;
}

uint16_t GenerateNayaxVendRequestCommand(uint8_t id,uint16_t value)
{
	GenerateNayaxCommand((uint8_t *)&ucDefaultVendRequestBytes,sizeof(ucDefaultVendRequestBytes), id);
	TelevendOutBuffer[NAYAX_PRICE_INDEX]=(uint8_t)value;
	TelevendOutBuffer[NAYAX_PRICE_INDEX+1]=(uint8_t)(value>>8);
	TelevendOutBuffer[NAYAX_PRODUCT_INDEX]=(uint8_t)NAYAX_PRODUCT_CODE;
	TelevendOutBuffer[NAYAX_PRODUCT_INDEX+1]=(uint8_t)(NAYAX_PRODUCT_CODE>>8);
	return sizeof(ucDefaultVendRequestBytes);

}
uint16_t GenerateNayaxCashRequestCommand(uint8_t id,uint16_t value)
{
	GenerateNayaxCommand((uint8_t *)&ucDefaultCashRequestBytes,sizeof(ucDefaultCashRequestBytes), id);
	TelevendOutBuffer[NAYAX_PRICE_INDEX]=(uint8_t)value;
	TelevendOutBuffer[NAYAX_PRICE_INDEX+1]=(uint8_t)(value>>8);
	TelevendOutBuffer[NAYAX_PRODUCT_INDEX]=(uint8_t)NAYAX_PRODUCT_CODE;
	TelevendOutBuffer[NAYAX_PRODUCT_INDEX+1]=(uint8_t)(NAYAX_PRODUCT_CODE>>8);
	return sizeof(ucDefaultCashRequestBytes);
}

void SendNayaxCommand()
{
	uint16_t crcData;
	if (TelevendCommandBufferPoint.QueueLen>0)	
	{
		uint16_t head,i;
		uint16_t bufferLength;
		uint8_t command;
		head= TelevendCommandBufferPoint.Head;
		for (i=head;i<TelevendCommandBufferPoint.Tail;i++)
		{
			command=TelevendCommandBuffer[i];
			bufferLength=0;
#ifdef DEBUG_TELEVEND
				printf("\r\n");
#endif			
			if(command==NAYAX_SEND_INFO)//上传MCI信息，获取nayax配置
			{
				bufferLength=GenerateNayaxInfoCommand();
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_CONFIG;
				ucNayaxResponseBytesCount=44;
				ucResponseFunctionCode=NAYAX_CONFIG_CODE;
				ucResponseMDBCode=0;
#ifdef DEBUG_TELEVEND
				printf("Send Firmware info, wait Config\r\n");
#endif
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
			}
			else if(command==NAYAX_SEND_GET_TIME)//获取Nayax设备时间
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultGetTimeBytes,sizeof(ucDefaultGetTimeBytes),ucNayaxCommunicationID);
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_TIME_ACK;
				ucNayaxResponseBytesCount=17;
				ucResponseFunctionCode=NAYAX_TIME_CODE;
				ucResponseMDBCode=0;
#ifdef DEBUG_TELEVEND
				printf("Send Get Time, wait Time ACK\r\n");
#endif
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
			}			
			else if(command==NAYAX_SEND_ALIVE)
			{
				//AliveCommand中ID=1
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultKeepAliveBytes,sizeof(ucDefaultKeepAliveBytes),ucNayaxCommunicationID);
				ucNayaxCommunicationID++;
				if(ucNayaxWaitLabel==NAYAX_IDLE)
				{
					ucNayaxWaitLabel=NAYAX_WAIT_ALIVE_ACK;
					ucResponseFunctionCode=NAYAX_ACK_CODE;
					ucResponseMDBCode=0;
					//如果进入ALIVE_ACK等待,要设置NAYAX_WAIT_ALIVE_ACK的超时时间
					ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
					ui16TCROverTimeIndex=0;
				
				}
				else	if(ucNayaxWaitLabel==NAYAX_WAIT_BEGIN)			
				{
					ucResponseFunctionCode=NAYAX_MDB_CODE;
					ucResponseMDBCode=NAYAX_MDB_BEGIN;
					//等待刷卡的步骤需要设置超时，超时后返回默认价格
					ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				}
#ifdef DEBUG_TELEVEND
					printf("Keep Alive, wait ACK\r\n");
#endif					
				ucNayaxResponseBytesCount=12;
			}
			else if(command==NAYAX_SEND_ENABLE)
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultEnableBytes,sizeof(ucDefaultEnableBytes),ucNayaxCommunicationID);
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_ENABLE_ACK;
				ucNayaxResponseBytesCount=12;
				ucResponseFunctionCode=NAYAX_ACK_CODE;
				ucResponseMDBCode=0;
#ifdef DEBUG_TELEVEND
				printf("Send Enable, wait ACK\r\n");
#endif
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
			}
			else if(command==NAYAX_SEND_LAYOUT)
			{
				bufferLength=GenerateNayaxLayoutCommand(ucNayaxCommunicationID);
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_LAYOUT_ACK;
				ucNayaxResponseBytesCount=24;
				ucResponseFunctionCode=NAYAX_ACK_LAYOUT;
#ifdef DEBUG_TELEVEND
				printf("Send Layout\r\n");
#endif
				ui16TCROverTimeCount=20;//ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
			}

			else if(command==NAYAX_SEND_MESSAGE)//按键后输出字符串到刷卡器上显示
			{
////				bufferLength=GenerateNayaxMessageCommand(ucNayaxCommunicationID);
////				ucNayaxCommunicationID++;
////				ucNayaxResponseBytesCount=12;

////				//NAYAX_WAIT_BEGIN超时时间改为runConfig.ui16ContinuousOutPutDelayCount，默认10s
////				ui16TCROverTimeCount=nayaxRunConfig.ui16ContinuousOutPutDelayCount;

////				ucResponseFunctionCode=NAYAX_MESSAGE_CODE;
////				ucResponseMDBCode=0;
////#ifdef DEBUG_TELEVEND
////				printf("Send Message, wait ACK\r\n");
////#endif
			}
			else if(command==NAYAX_SEND_BEGIN_ACK)
			{
				//连发两个，还有一个Vend Request
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultACKBytes,sizeof(ucDefaultACKBytes),ucNayaxResponseID);
				//非预授权模式下，后续会发送一个付款请求命令，在进入等待付款请求的应答
				ucNayaxWaitLabel=NAYAX_WAIT_REQUEST_ACK;
				ucResponseFunctionCode=NAYAX_ACK_CODE;
				ucResponseMDBCode=0;
				ucNayaxResponseBytesCount=12;
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Send Begin Session ACK\r\n");
#endif
			}
			else if(command==NAYAX_SEND_COIN_REQUEST)
			{
				uint8_t head=SendCoinDataBufferPoint.Head;
				uint8_t tail=SendCoinDataBufferPoint.Tail;
				uint16_t ui16CashValue=0;

				if (head<tail && SendCoinDataBufferPoint.QueueLen>0)
				{
					ui16CashValue=u16CoinTypeValues[(SendCoinDataBuffer[head]&0xF)-1];
					ucNayaxSendCoinStatus=11;
				}
				if (ui16CashValue>0)
				{
#ifdef DEBUG_TELEVEND
					printf("Send Cash Request:%.1f ,wait ACK\r\n",ui16CashValue/100.0f);
#endif
					ucCoinNayaxID=ucNayaxCommunicationID;
					bufferLength=GenerateNayaxCashRequestCommand(ucNayaxCommunicationID,ui16CashValue);
					ucNayaxCommunicationID++;
					ucNayaxWaitLabel=NAYAX_WAIT_BEGIN;

					ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
					ui16TCROverTimeIndex=0;
					ucNayaxCoinInterval=0;
					ucNayaxAfterCoinDelay=NAYAX_COIN_INTERNAL;
					ucNayaxResponseBytesCount=12;

					ucResponseFunctionCode=NAYAX_ACK_CODE;
					ucResponseMDBCode=0;
				}
				else
				{
					ClearQueue((typQueuePoint *)&SendCoinDataBufferPoint);
					bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultKeepAliveBytes,sizeof(ucDefaultKeepAliveBytes),ucNayaxCommunicationID);
					ucNayaxCommunicationID++;
					if(ucNayaxWaitLabel==NAYAX_IDLE)
					{
						ucNayaxWaitLabel=NAYAX_WAIT_ALIVE_ACK;
						ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
						ui16TCROverTimeIndex=0;
					}
					else	if(ucNayaxWaitLabel==NAYAX_WAIT_BEGIN)			
					{
						ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
						ui16TCROverTimeIndex=0;
					}
					ucNayaxResponseBytesCount=12;
#ifdef DEBUG_TELEVEND
					printf("Coin Buffer Error, Keep Alive, wait ACK\r\n");
#endif
					ucResponseFunctionCode=NAYAX_ACK_CODE;
					ucResponseMDBCode=0;
				}
			}
			else if(command==NAYAX_SEND_REQUEST)
			{
				bufferLength=GenerateNayaxVendRequestCommand(ucNayaxCommunicationID,ui16TouchlessCardValue);
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_REQUEST_ACK;
				ucNayaxResponseBytesCount=12;
				ucResponseFunctionCode=NAYAX_TRANS_DATA_CODE;
				ucResponseMDBCode=0;
				
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
				//交易开始关闭投币机
				ucCoinValidatorStatus=DISABLE_COIN_VALIDATOR;
				
#ifdef DEBUG_TELEVEND
				printf("Send Vend Request, wait ACK\r\n");
#endif
			}
			else if(command==NAYAX_SEND_TRANS_ACK)
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultACKBytes,sizeof(ucDefaultACKBytes),ucNayaxResponseID);
				ucNayaxWaitLabel=NAYAX_WAIT_APPROVE;
				ucNayaxResponseBytesCount=12;
				ucResponseFunctionCode=NAYAX_MDB_CODE;
				ucResponseMDBCode=NAYAX_MDB_APPROVE;
				
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Send Transfer Data ACK, wait Vend Approve\r\n");
#endif
			}
			else if(command==NAYAX_SEND_APPROVE_ACK)
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultACKBytes,sizeof(ucDefaultACKBytes),ucNayaxResponseID);
				//连发两个,发送完NAYAX_SEND_APPROVE_ACK后,还要发送NAYAX_SEND_VEND_SUC
				ucNayaxWaitLabel=NAYAX_WAIT_SUC_ACK;
				ucNayaxResponseBytesCount=12;
				ucResponseFunctionCode=NAYAX_TRANS_DATA_CODE;
				ucResponseMDBCode=0;
				
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Send Approve ACK\r\n");
#endif
			}
			else if(command==NAYAX_SEND_VEND_SUC)
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultVendSuccessBytes,sizeof(ucDefaultVendSuccessBytes),ucNayaxCommunicationID);
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_SUC_ACK;
				ucNayaxResponseBytesCount=12;
				ucResponseFunctionCode=NAYAX_TRANS_DATA_CODE;
				ucResponseMDBCode=0;

				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Send Vend Success, wait ACK\r\n");
#endif
			}
			else if(command==NAYAX_SEND_COMPLETE)
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultSessionCompleteBytes,sizeof(ucDefaultSessionCompleteBytes),ucNayaxCommunicationID);
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_COMPLETE_ACK;
				ucNayaxResponseBytesCount=12;
				ucResponseFunctionCode=NAYAX_MDB_CODE;
				ucResponseMDBCode=NAYAX_MDB_END;

				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Send Session Complete, wait ACK\r\n");
#endif
			}
			else if(command==NAYAX_SEND_END_ACK)
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultACKBytes,sizeof(ucDefaultACKBytes),ucNayaxResponseID);
				//连发两个,发送完NAYAX_SEND_END_ACK后,还要发送NAYAX_SEND_DISABLE
				//交易完成后不发送NAYAX_SEND_DISABLE命令
				ucNayaxWaitLabel=NAYAX_WAIT_DISABLE_ACK;
				ucResponseFunctionCode=NAYAX_ACK_CODE;
				ucResponseMDBCode=0;
				ucNayaxResponseBytesCount=12;
				
				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Send Session End ACK\r\n");
#endif
			}	
			else if(command==NAYAX_SEND_DISABLE)
			{
				bufferLength=GenerateNayaxCommand((uint8_t *)&ucDefaultDisableBytes,sizeof(ucDefaultDisableBytes),ucNayaxCommunicationID);
				ucNayaxCommunicationID++;
				ucNayaxWaitLabel=NAYAX_WAIT_DISABLE_ACK;
				ucNayaxResponseBytesCount=12;
				ucResponseFunctionCode=NAYAX_ACK_CODE;
				ucResponseMDBCode=0;

				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Send Disable, wait ACK\r\n");
#endif
			}	

			if(bufferLength>0)
			{
				crcData=CalculateCRCforCCITT((uint8_t *)&TelevendOutBuffer[0],0,bufferLength-2,SEED_CCITT);
				TelevendOutBuffer[bufferLength-2]=crcData;
				TelevendOutBuffer[bufferLength-1]=(uint8_t)(crcData>>8);
				televend_uart_send_data((uint8_t *)&TelevendOutBuffer,bufferLength);
			}
		}
	}
	ClearQueue((typQueuePoint *)&TelevendCommandBufferPoint);
}



void SendInstantACKResponse(uint8_t *ackData,uint8_t ackLength,uint8_t ucResponseID)
{
	uint16_t currentDataLength=GenerateNayaxCommand(ackData,ackLength,ucResponseID);
	uint16_t crcData=CalculateCRCforCCITT((uint8_t *)&TelevendOutBuffer[0],0,currentDataLength-2,SEED_CCITT);
	TelevendOutBuffer[currentDataLength-2]=crcData;
	TelevendOutBuffer[currentDataLength-1]=(uint8_t)(crcData>>8);
	televend_uart_send_data((uint8_t *)&TelevendOutBuffer[0],currentDataLength);	
}

uint16_t FindNayaxInBufferDataHead(uint8_t *dataBuffer,uint16_t bufferIndex,uint16_t bufferLength, uint16_t *ui16CurrentBufferHeadIndex)
{
	uint16_t currentDataLength,ui16CRCValue,crcValueIndex;
	uint16_t startIndex=bufferIndex,currentIndex=bufferIndex;
	uint16_t finalDataLength=0;
	uint8_t isSourceByteCorrect=FALSE;

	currentDataLength=0;
	do{
		startIndex=currentIndex;

		//判断SOURCE和DEST字节是否正确
		if(ucNayaxWaitLabel>=NAYAX_WAIT_ALIVE_ACK)
		{
			isSourceByteCorrect=(ucNayaxAmitSourceHigh==dataBuffer[startIndex+NAYAX_SOURCE_INDEX] && 
											ucNayaxAmitSourceLow==dataBuffer[startIndex+NAYAX_SOURCE_LSB_INDEX] && 
											ucNayaxDeviceSourceHigh==dataBuffer[startIndex+NAYAX_DEST_INDEX] && 
											ucNayaxDeviceSourceLow==dataBuffer[startIndex+NAYAX_DEST_LSB_INDEX]);
		}
		else
		{
			isSourceByteCorrect = TRUE;
		}
		if (isSourceByteCorrect)
		{
			currentDataLength=((uint16_t)dataBuffer[currentIndex+1])<<8;
			currentDataLength+=dataBuffer[currentIndex];
			crcValueIndex=currentIndex+currentDataLength;
			if (bufferLength<crcValueIndex+2)
			{
#ifdef DEBUG_TELEVEND
					printf("Length Err!!!\r\n");
#endif 				
				break;
			}

			ui16CRCValue=((uint16_t)dataBuffer[crcValueIndex+1])<<8;
			ui16CRCValue+=dataBuffer[crcValueIndex];

			//从起始位置开始校验
			if(TRUE||ui16CRCValue==CalculateCRCforCCITT((uint8_t *)&dataBuffer[bufferIndex],startIndex,currentDataLength,SEED_CCITT))
			{
				ucNayaxResponseID=dataBuffer[startIndex+NAYAX_PACKAGE_ID_INDEX];
				*ui16CurrentBufferHeadIndex=startIndex;
        finalDataLength=currentDataLength;

				if((ucNayaxWaitLabel==NAYAX_WAIT_BEGIN || ucNayaxWaitLabel==NAYAX_WAIT_MESSAGE_STATUS) && dataBuffer[startIndex+NAYAX_FUNCTION_CODE_INDEX]==NAYAX_MDB_CODE)
				{
					return finalDataLength;
				}
				else if(ucNayaxWaitLabel==NAYAX_WAIT_BEGIN && dataBuffer[startIndex+NAYAX_FUNCTION_CODE_INDEX]==NAYAX_BUTTON_EVENT_CODE && dataBuffer[startIndex+NAYAX_FUNCTION_CODE_INDEX]==NAYAX_PARAMETER_CODE)
				{ 
					return finalDataLength;
				}

				if (dataBuffer[startIndex+NAYAX_FUNCTION_CODE_INDEX]==ucResponseFunctionCode)
				{
					return finalDataLength;
//					if (ucResponseFunctionCode==NAYAX_MDB_CODE && dataBuffer[startIndex+NAYAX_FUNCTION_CODE_INDEX+1]==ucResponseMDBCode)
//					{
//						 return finalDataLength;
//					}
//					else
//					{
//						return finalDataLength;
//					}
				}
				else
				{
				}
			}
			else
			{
				return 0;
			}
      currentIndex+=currentDataLength+1;
		}
		else
		{			
			if (bufferLength>100)
			{
				if ( dataBuffer[startIndex]==0x09 && dataBuffer[startIndex+4]==0xFF 
					&& dataBuffer[startIndex+5]==0xFF && dataBuffer[startIndex+6]==0xFF 
					&& dataBuffer[startIndex+7]==0xFF)
				{
					ucIsFoundReset=TRUE;
					return 0;
				}
			}
		}
		currentIndex+=1;
	} while (currentIndex<bufferLength);
	return finalDataLength;
}


void SetNayaxTime(uint8_t *nayaxTime)
{
	uint8_t timeData[8];
	uint16_t year=nayaxTime[0]+2000;
	timeData[0]=year/100;
	timeData[1]=year%100;
	timeData[2]=nayaxTime[1];
	timeData[3]=nayaxTime[2];
	timeData[4]=1;
	timeData[5]=nayaxTime[3];
	timeData[6]=nayaxTime[4];
	timeData[7]=nayaxTime[5];
	RTC_Set((uint8_t *)&timeData[0]);
#ifdef DEBUG_TELEVEND
	printf("%02d%02d-%02d-%02d %02d:%02d:%02d\r\n",timeData[0],timeData[1],timeData[2],timeData[3],timeData[5],timeData[6],timeData[7]);
#endif
}


void ProccessNayaxUARTInBuffer()
{
	uint8_t ucCommand = NAYAX_IDLE;
	uint8_t ucFunctionCode,ucACKCode;
	uint8_t proccessStatus=FALSE;
	
	uint16_t ui16CurrentBufferHeadIndex=0;
	uint16_t currentDataLength;
	uint8_t	 ucIsSpecialPass=FALSE;

	if(TelevendInBufferPoint.QueueLen>=ucNayaxResponseBytesCount)
	{
#ifdef DEBUG_TELEVEND
		uint16_t i,ui16Length;
		printf("RX:%03d\r\n",TelevendInBufferPoint.QueueLen);
		ui16Length = TelevendInBufferPoint.QueueLen;//(TelevendInBufferPoint.QueueLen>50)?50:TelevendInBufferPoint.QueueLen;
		for(i=0;i<ui16Length;i++)
		{
			uint8_t dataValue=TelevendInBuffer[i];
			printf("%02x ",dataValue);
		}
		printf("\r\n"); 		
#endif          

		if(ucNayaxWaitLabel==NAYAX_WAIT_RESET && TelevendInBufferPoint.QueueLen!=ucNayaxResponseBytesCount)
		{
			ClearQueue((typQueuePoint *)&TelevendInBufferPoint);
			return;
		}
		currentDataLength=FindNayaxInBufferDataHead((uint8_t *)&TelevendInBuffer,0,TelevendInBufferPoint.QueueLen,(uint16_t *)&ui16CurrentBufferHeadIndex);
                
		//等待流量脉冲过程中，无需判断接收数据的准确性，直接进入数据处理
    if(currentDataLength>0 || ucNayaxWaitLabel==NAYAX_WAIT_FLOW_PULSE)
		{
			//显示接收数据的功能码
			ucFunctionCode=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX];
#ifdef DEBUG_TELEVEND
			printf("Reply Function Code:%02x\r\n",ucFunctionCode);
#endif
			proccessStatus=TRUE;
			//设备功能码是应答，说明MCI刚发送了命令，在等待应答
			//如果发送命令，返回ACK，说明存在问题
			if(ucFunctionCode==NAYAX_ACK_CODE)
			{
				ucACKCode=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1];
				//功能码是应答，但不是正确的应答，说明存在错误，不能进行后续处理
				if(ucACKCode!=NAYAX_ACK_PASS)
				{
#ifdef DEBUG_TELEVEND
					printf("ACK response Error:%02x\r\n",ucACKCode);
#endif
					proccessStatus=FALSE;
				}
			}
			else if(ucFunctionCode==NAYAX_PARAMETER_CODE)
			{
				//从读卡器读取格式和文字价格信息(Set Parameter, 0x0E)
				uint16_t currentIndex=ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1;
				uint8_t attribute1=TelevendInBuffer[currentIndex];
				uint8_t attribute2=TelevendInBuffer[currentIndex+1];
				uint8_t senderID=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_PACKAGE_ID_INDEX];
				//attribute 7700
				if(attribute1==0x14 && attribute2==0x1E)
				{
#ifdef DEBUG_TELEVEND
					printf("Find attr7700\r\n");
#endif
//					uint8_t layoutResult=ProcessLayoutParametersFromNayax((uint8_t *)&TelevendInBuffer[currentIndex+2]);
					//出错时，不保存数据
//					if(layoutResult)
//					{
//						SaveConfigInFlash();
//					}
					//重启与读卡器的连接
					ucIsFoundReset=TRUE;
				}
				//发送应答
				SendInstantACKResponse((uint8_t *)&ucDefaultACKBytes,sizeof(ucDefaultACKBytes),senderID);
				proccessStatus=FALSE;
			}
			else if(ucFunctionCode==NAYAX_BUTTON_EVENT_CODE)
			{
				proccessStatus=TRUE;
			}
		}
		if (ucIsFoundReset)
		{
			proccessStatus=FALSE;
#ifdef DEBUG_TELEVEND
			printf("Find Reset!\r\n");
#endif
		}
	}
	//若不存在足够的数据，但当前为一些特殊的等待步骤，可以直接进行后续处理
	else if(ucNayaxWaitLabel==NAYAX_WAIT_FLOW_PULSE)
	{
		ucIsSpecialPass=TRUE;
		proccessStatus=TRUE;
	}
	if(proccessStatus==TRUE)
	{
		if (ucNayaxWaitLabel==NAYAX_WAIT_RESET)
		{
			//故障指示灯灭
			TELEVEND_LED_OFF;	
			if (ucFunctionCode==NAYAX_RESET_CODE)
			{
				ucNayaxCommunicationID=0;
				ucCommand=NAYAX_SEND_INFO;
				ucNayaxWaitLabel=NAYAX_IDLE;
				ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
#ifdef DEBUG_TELEVEND
				printf("Find Reset,Send Info\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_CONFIG)
		{
			if (ucFunctionCode==NAYAX_CONFIG_CODE)
			{
				ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
				ucCommand=NAYAX_SEND_GET_TIME;						
				ucNayaxWaitLabel=NAYAX_WAIT_TIME_ACK;
				//更新DeviceSourceCode
				ucNayaxAmitSourceHigh=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_SOURCE_INDEX];
				ucNayaxAmitSourceLow=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_SOURCE_LSB_INDEX];
				ucNayaxDeviceSourceHigh=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_DEST_INDEX];
				ucNayaxDeviceSourceLow=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_DEST_LSB_INDEX];
#ifdef DEBUG_TELEVEND
				printf("Find Config,Send Get Time\r\n");
				printf("AmitSource:%02x %02x\r\n",ucNayaxAmitSourceHigh,ucNayaxAmitSourceLow);
				printf("DeviceSource:%02x %02x\r\n",ucNayaxDeviceSourceHigh,ucNayaxDeviceSourceLow);
				RequestData(1000);

				if(nayaxConfig.ucIsVPOS==1) 	printf("AMIT Device\r\n");
				else 														printf("VPOS Device\r\n");
#endif				
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_TIME_ACK)
		{
			if(ucFunctionCode==NAYAX_TIME_CODE)
			{
				ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
				ucCommand=NAYAX_SEND_ALIVE;
				ucNayaxWaitLabel=NAYAX_IDLE;
				//设置时间
				SetNayaxTime((uint8_t *)&TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1]);
#ifdef DEBUG_TELEVEND
				printf("Find Time Data,Send Alive\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_ALIVE_ACK)
		{
			if (ucFunctionCode==NAYAX_ACK_CODE || ucFunctionCode==NAYAX_TIME_CODE || ucFunctionCode==NAYAX_MESSAGE_CODE)
			{	
				ucNayaxWaitLabel=NAYAX_IDLE;
#ifdef DEBUG_TELEVEND
				printf("AdBlue:%2d\r\n",ucCurrentAdBlueLtrIndex);
				printf("Find Alive ACK,Send Enable\r\n");
#endif
				ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
				ucCommand=NAYAX_SEND_ENABLE;
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_ENABLE_ACK)
		{
			if (ucFunctionCode==NAYAX_ACK_CODE)
			{
#ifdef DEBUG_TELEVEND
				printf("Find Enable ACK\r\n");
#endif
				//新读卡器设置Layout界面
				if(nayaxConfig.ucIsVPOS==2)
				{
					//根据Layout ID设置读卡器界面
					ucCommand=NAYAX_SEND_LAYOUT;						
					ucNayaxWaitLabel=NAYAX_WAIT_LAYOUT_ACK;
#ifdef DEBUG_TELEVEND
					printf("VPOS: Set layout\r\n");
#endif
				}
				else
				{
					//旧读卡器进入等待刷卡流程
					ucCommand=NAYAX_SEND_ALIVE;						
					ucNayaxWaitLabel=NAYAX_WAIT_BEGIN;
#ifdef DEBUG_TELEVEND
					printf("AMIT: Wait card\r\n");
#endif
				}
				ucIsSendPriceMessage=FALSE;
				ui16TCROverTimeCount=100;//ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_LAYOUT_ACK)
		{
			if (ucFunctionCode==NAYAX_ACK_LAYOUT)
			{
				//两条应答：第一条为普通ACK,第二条为命令ACK
				uint8_t ackStartIndex=ui16CurrentBufferHeadIndex;
				if(TelevendInBuffer[ackStartIndex]==0x0A)
				{
					uint8_t ucLayoutAckFunctionCode,ucLayoutAckCode,ucLayoutAckID;
					ucLayoutAckFunctionCode=TelevendInBuffer[ackStartIndex+NAYAX_FUNCTION_CODE_INDEX];
					ucLayoutAckCode=TelevendInBuffer[ackStartIndex+9];
					if(ucLayoutAckFunctionCode==0x09 && ucLayoutAckCode==0)
					{
						ucLayoutAckID=TelevendInBuffer[ackStartIndex+NAYAX_PACKAGE_ID_INDEX];
#ifdef DEBUG_TELEVEND
						printf("Find Layout Two ACK,Return Layout ACK\r\n");
#endif						
						SendInstantACKResponse((uint8_t *)&ucDefaultLayoutACKDataBytes,sizeof(ucDefaultLayoutACKDataBytes),ucLayoutAckID);
#ifdef DEBUG_TELEVEND
						printf("Send Alive,Wait Begin\r\n");
#endif		
						ucCommand=NAYAX_SEND_ALIVE;						
						ucNayaxWaitLabel=NAYAX_WAIT_BEGIN;
						ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
						
						ucIsSendPriceMessage=FALSE;
						ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
						ui16TCROverTimeIndex=0;
					}
				}
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_BEGIN)//等待刷卡
		{
			//得到刷卡信息
			if (ucFunctionCode==NAYAX_MDB_CODE || ucFunctionCode==NAYAX_BUTTON_EVENT_CODE )
			{
				if (ucFunctionCode==NAYAX_MDB_CODE)
				{
					uint8_t ucMDBBegin=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1];
					if(ucMDBBegin==NAYAX_MDB_BEGIN)
					{
						//开始交易指示灯亮
						ADBLUE_LED_ON;
						//发送的ID应该和Amit发送过来的ID一样大,ucNayaxCommunicationID不变
						ucCommand=NAYAX_SEND_BEGIN_ACK;
						AddDataToQueue(ucCommand, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
#ifdef DEBUG_TELEVEND
						printf("Find Session Begin\r\n");
#endif
						//多加一个应答
						ucCommand=NAYAX_SEND_REQUEST;
						ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
						ucNayaxWaitLabel=NAYAX_IDLE;
					}
				}
				else
				{
					uint8_t buttonIndex=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+3];
					if(buttonIndex>=6)
					{
#ifdef DEBUG_TELEVEND
						printf("Find Button Press:%03d\r\n",buttonIndex);
#endif
					}
					else
					{
						uint8_t resposneID1;
						double dblPrice=0;
						//交易开始，指示灯亮
						ADBLUE_LED_ON;
						
						ucCurrentAdBlueLtrIndex = buttonIndex;
						
						ui16TouchlessCardValue=nayaxConfig.Price[buttonIndex];
#ifdef DEBUG_TELEVEND
						dblPrice=ui16TouchlessCardValue/100.0;
						printf("Find Button Press:%02.2f(%d),Send Request\r\n",dblPrice,buttonIndex);
#endif
						NayaxBottonID = buttonIndex+1;
						resposneID1=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_PACKAGE_ID_INDEX];
						SendInstantACKResponse((uint8_t *)&ucDefaultLayoutACKDataBytes,sizeof(ucDefaultLayoutACKDataBytes),resposneID1);
						ucCommand=NAYAX_SEND_REQUEST;
						ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
						ucNayaxWaitLabel=NAYAX_IDLE;
					}
				}
			}
			if (ucFunctionCode==NAYAX_ACK_CODE || ucFunctionCode==NAYAX_MESSAGE_CODE)
			{			
				//未收到刷卡信息,发送KEEP ALIVE持续等待
				uint8_t resposneID=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_PACKAGE_ID_INDEX];
				ucCommand=RefreshAdblueWaitBeginStatus(resposneID);

				//20191205:adblue按钮发送价格至Nayax显示器
//				if (ucIsSendPriceMessage==FALSE && ucNewAdBlueButtonIndex>0 && ucCommand==NAYAX_SEND_ALIVE)
//				{
//					ui16TCROverTimeIndex=0;
//					ucNewAdBlueButtonIndex=0;

//					ucIsSendPriceMessage=TRUE;
//					ucCommand=NAYAX_SEND_MESSAGE;	
//					AddDataToQueue(ucCommand, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
//					ucCommand=NAYAX_SEND_ALIVE;	
//					ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
//				}
//				else
//				{
//					ucTelevendCommandWaitIndex=0;
//				}
				ucNayaxWaitLabel=NAYAX_WAIT_BEGIN;

				//等待刷卡的步骤需要设置超时，超时后重新返回默认价格
				if(ucCurrentAdBlueLtrIndex==0)
				{
					ui16TCROverTimeIndex=0;                          
				}
//				else
//				{
//					//如果是顾客手动按钮，超时后，结束等待
//					proccessStatus=FALSE;

//					//NAYAX_WAIT_BEGIN超时时间改为runConfig.ui16ContinuousOutPutDelayCount，默认10s
//					ui16TCROverTimeCount=nayaxRunConfig.ui16ContinuousOutPutDelayCount;

//				}
				ClearQueue((typQueuePoint *)&TelevendCommandBufferPoint);
	                    
				if(ucIsChangingLayout)
				{
					ucIsChangingLayout=FALSE;
						//根据Layout ID设置读卡器界面
					ucCommand=NAYAX_SEND_LAYOUT;						
					ucNayaxWaitLabel=NAYAX_WAIT_LAYOUT_ACK;
#ifdef DEBUG_TELEVEND
					printf("VPOS: Set New Layout\r\n");
#endif
				}
				else
				{
#ifdef DEBUG_TELEVEND
					printf("Not Begin,Keep Alive\r\n");
#endif
				}
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_REQUEST_ACK)
		{
			if (ucFunctionCode==128)
			{
				proccessStatus=FALSE;

			}
			if (ucFunctionCode==NAYAX_ACK_CODE)
			{
				ucCommand=NAYAX_SEND_ALIVE;						
				ucNayaxWaitLabel=NAYAX_WAIT_TRANS_DATA;
				//不立即发送
				ucTelevendCommandWaitIndex=0;

				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
				proccessStatus=TRUE;
	#ifdef DEBUG_TELEVEND
				printf("Find Request ACK\r\n Send Alive,Wait for Transfer Data\r\n");
	#endif
			}
			else	if (ucFunctionCode==NAYAX_TRANS_DATA_CODE)
			{
				//发送的ID应该和Amit发送过来的ID一样大,ucNayaxCommunicationID不变
				ucCommand=NAYAX_SEND_TRANS_ACK;
				ucNayaxWaitLabel=NAYAX_IDLE;
				//立即发送
				ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
				ui16TCROverTimeIndex=0;
	#ifdef DEBUG_TELEVEND
				printf("Find Transfer Data\r\n");
	#endif
			}
			else if (ucFunctionCode==NAYAX_MDB_CODE)				//Vend Denied
			{
				uint8_t ucMDBDenied=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1];
				//交易拒绝
				if (ucMDBDenied==NAYAX_MDB_VENIED)
				{
					ucCurrentAdBlueLtrIndex=0;

					//收到NAYAX_MDB_VENIED后,直接发送Complete
					ucCommand=NAYAX_SEND_DENIED_ACK;
					AddDataToQueue(ucCommand, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
					ucCommand=NAYAX_SEND_COMPLETE;
					ucNayaxWaitLabel=NAYAX_IDLE;
					ui16TCROverTimeIndex=0;
	#ifdef DEBUG_TELEVEND
					printf("Find Denied ACK\r\n");
	#endif
				}
			}
		}				
		else if (ucNayaxWaitLabel==NAYAX_WAIT_TRANS_DATA)
		{
			//需要等待，可能存在Vend Denied数据
			if (ucFunctionCode==NAYAX_TRANS_DATA_CODE)
			{
				uint8_t firstData=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1];
				uint8_t secondData=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+2];
				if(firstData==0x01 && secondData==0x08)//主动取消或者等待刷卡超时
				{
					uint8_t resposneID1=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_PACKAGE_ID_INDEX];
					SendInstantACKResponse((uint8_t *)&ucDefaultACKBytes,sizeof(ucDefaultACKBytes),resposneID1);

					//等待Vend Denied
					ucNayaxWaitLabel=NAYAX_WAIT_TRANS_DATA;
					
#ifdef DEBUG_TELEVEND
					printf("Wait Transfer Data overtime,Wait Cancel!\r\n");
#endif
				}
				else
				{
					//发送的ID应该和Amit发送过来的ID一样大,ucNayaxCommunicationID不变
					ucCommand=NAYAX_SEND_TRANS_ACK;
					ucNayaxWaitLabel=NAYAX_IDLE;
					ui16TCROverTimeIndex=0;
					ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
#ifdef DEBUG_TELEVEND
					printf("Find Transfer Data,Single\r\n");
#endif
				}
			}
			else if (ucFunctionCode==NAYAX_MDB_CODE)				//Vend Denied
			{
				uint8_t ucMDBDenied=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1];
				if (ucMDBDenied==NAYAX_MDB_VENIED)//交易拒绝
				{
					ucCurrentAdBlueLtrIndex=0;
					ui16CurrentAdBluePulses=0;
					ui16TCROverTimeIndex=0;
					//发送的ID应该和Amit发送过来的ID一样大,ucNayaxCommunicationID不变
					//收到NAYAX_MDB_VENIED后,直接发送Complete
					ucCommand=NAYAX_SEND_COMPLETE;
					ucNayaxWaitLabel=NAYAX_IDLE;
	#ifdef DEBUG_TELEVEND
					printf("Find Denied ACK,Send Complete\r\n");
	#endif
				}
			}
			else if (ucFunctionCode==NAYAX_ACK_CODE)
			{						
				ucCommand=NAYAX_SEND_ALIVE;
				ucNayaxWaitLabel=NAYAX_WAIT_TRANS_DATA;
				ucTelevendCommandWaitIndex=0;
				proccessStatus=TRUE;
	#ifdef DEBUG_TELEVEND
				printf("Not Transfer Data,Find Alive ACK,Keep Alive\r\n");
				
	#endif
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_APPROVE)
		{
			if (ucFunctionCode==NAYAX_MDB_CODE)
			{
				uint8_t ucMDBApprove=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1];
				if(ucMDBApprove==NAYAX_MDB_APPROVE)						
				{
					if (ui16TouchlessCardValue>0)
					{
						uint8_t temp=0;
						//输出脉冲，刷卡成功
						ui16CurrentAdBluePulses=nayaxConfig.Price[ucCurrentAdBlueLtrIndex]*10;
						ProcessCardTransaction(ui16TouchlessCardValue);
						
						fwdgt_counter_reload();
						temp = (NayaxBottonID<<4)|(uint8_t)((ui16TouchlessCardValue>>8)&0xF);
						AddDataToQueue(temp,(typQueuePoint *)&TelevendRecordBufferPoint,(uint8_t *)&TelevendRecordBuffer[0]);		
						temp = (uint8_t)(ui16TouchlessCardValue&0xFF);
						TelevendRecordBuffer[1][TelevendRecordBufferPoint.Tail-1] = temp;
						
						runConfig.CardSum += ui16TouchlessCardValue;
						flash_update_runconfig();
						
						ucCurrentAdBlueLtrIndex = 0;
						NayaxBottonID = 0;
					}
					else
					{
#ifdef DEBUG_TELEVEND
						printf("No Charge!\r\n");
#endif
					}
					//收到NAYAX_WAIT_APPROVE后,连发两个命令
					ucCommand=NAYAX_SEND_APPROVE_ACK;
					AddDataToQueue(ucCommand, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
					ucCommand=NAYAX_SEND_VEND_SUC;
					ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
					ucNayaxWaitLabel=NAYAX_IDLE;
#ifdef DEBUG_TELEVEND
					printf("Find Approve\r\n");
#endif
				}
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_SUC_ACK)
		{
			if (ucFunctionCode==NAYAX_ACK_CODE)
			{
				ucCommand=NAYAX_SEND_COMPLETE;
				ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;		
				ucNayaxWaitLabel=NAYAX_WAIT_COMPLETE_ACK;
#ifdef DEBUG_TELEVEND
				printf("Find Vend Success ACK\r\n");
#endif
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_COMPLETE_ACK)
		{
			if (ucFunctionCode==NAYAX_ACK_CODE)
			{
				ucCommand=NAYAX_SEND_ALIVE;						
				ucNayaxWaitLabel=NAYAX_WAIT_END;

				ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
				ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
				printf("Find Complete ACK,Wait for End Session\r\n");
#endif
			}
			else if (ucFunctionCode==NAYAX_MDB_CODE)
			{
				if (TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1]==NAYAX_MDB_END)
				{
					ucNayaxWaitLabel=NAYAX_WAIT_END;
					ui16TCROverTimeCount=ui16DefaultNayaxOverTimeCount[ucNayaxWaitLabel];
					ui16TCROverTimeIndex=0;
#ifdef DEBUG_TELEVEND
					printf("Find END in Complete ACK,Wait for End Session\r\n");
#endif
				}
			}
		}		
		else if (ucNayaxWaitLabel==NAYAX_WAIT_END)
		{
			if (ucFunctionCode==NAYAX_MDB_CODE)
			{
				uint8_t ucMDBEnd=TelevendInBuffer[ui16CurrentBufferHeadIndex+NAYAX_FUNCTION_CODE_INDEX+1];
				if(ucMDBEnd==NAYAX_MDB_END)
				{
					//收到NAYAX_WAIT_END后,连发两个命令
					ucCommand=NAYAX_SEND_END_ACK;
					AddDataToQueue(ucCommand, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
					ucCommand=NAYAX_SEND_DISABLE;
					ucNayaxWaitLabel=NAYAX_IDLE;
					ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;

					//两个投币上传Nayax的过程郑家时间间隔,刷卡任务完成后，需要重新等待投币延时
//					ucNayaxCoinInterval=0;
//					ucNayaxAfterCoinDelay=NAYAX_COIN_INTERNAL;
	#ifdef DEBUG_TELEVEND
					printf("Find Session End\r\n");
	#endif
				}			
			}
			else if (ucFunctionCode==NAYAX_ACK_CODE)
			{						
				ucCommand=NAYAX_SEND_ALIVE;
				ucNayaxWaitLabel=NAYAX_WAIT_END;
				ucTelevendCommandWaitIndex=0;
	#ifdef DEBUG_TELEVEND
				printf("Not End. Find Alive ACK\r\n");
	#endif
			}
		}
		else if (ucNayaxWaitLabel==NAYAX_WAIT_DISABLE_ACK)
		{
			if (ucFunctionCode==NAYAX_ACK_CODE)
			{
	#ifdef DEBUG_TELEVEND
				printf("Find Disable ACK\r\n");
	#endif
//				if (ucFirstTCPConnection==RESET_TCP_WAITING)
//				{
//					//20190517:????????0x5A,???????
//					ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
//					ucNayaxWaitLabel=NAYAX_WAIT_TCP_CONNECTION;
//					ucCommand=NAYAX_CONNECT_TCP_SOCKET;
//					ucFirstTCPConnection=RESET_TCP_FINISH;			
//#ifdef DEBUG_TELEVEND
//					printf("Start to connect TCP server\r\n");
//#endif
//				}
//				else if (alarmQueuePoint.ui16Tail>0)
//				{
//					//20190710: ????alarm???
//					ucTelevendCommandWaitIndex=NAYAX_ALIVE_DELAY;
//					ucNayaxWaitLabel=NAYAX_WAIT_ALERT_ACK;
//					ucCommand=NAYAX_SEND_ALERT;
//#ifdef DEBUG_TELEVEND
//					printf("Start to send alert\r\n");
//#endif
//				}
//				else
				{
					ucTelevendCommandWaitIndex=0;
					ucCommand=NAYAX_SEND_ALIVE;
					ucNayaxWaitLabel=NAYAX_WAIT_FLOW_PULSE;
					//等待脉冲超时时间
					ui16TCROverTimeCount=ui16AdBlueFlowDelayCount;
					ui16TCROverTimeIndex=0;
	#ifdef DEBUG_TELEVEND
					printf("Start to wait flow pulse\r\n");
	#endif
				}		
			}
		}

		else if (ucNayaxWaitLabel==NAYAX_WAIT_FLOW_PULSE)
		{
			//非预授权模式下ui16CurrentAdBluePulses减到0,说明全部脉冲已经接收。
			//在等待脉冲的步骤中,preccessStatus变量一直不赋值为true。因此，只有两种情况，超时或者接收全部脉冲。
			if(ui16CurrentAdBluePulses==0)
			{
	#ifdef DEBUG_TELEVEND
				printf("Pulse Finish, Reset Status\r\n");
	#endif
				//结束交易指示灯--灭
				ADBLUE_LED_OFF;
				ucCommand=NAYAX_SEND_ALIVE;
				ucNayaxWaitLabel=NAYAX_IDLE;
				ucTelevendCommandWaitIndex=0;
				ui16TCROverTimeIndex=0; 
				//交易结束，开启投币机
				ucCoinValidatorStatus=INITIALIZE_COIN_VALIDATOR;
			}
			else if (ucFunctionCode==NAYAX_ACK_CODE && !ucIsSpecialPass)
			{
				ucCommand=NAYAX_IDLE;
				ucNayaxWaitLabel=NAYAX_WAIT_FLOW_PULSE;
#ifdef DEBUG_TELEVEND
				printf("Wait Pulse, Find Alive ACK\r\n");
#endif
			}
		}

		if(ucCommand!=NAYAX_IDLE)
		{
			AddDataToQueue(ucCommand, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
		}
	}
	if(proccessStatus==TRUE)
	{
		ClearQueue((typQueuePoint *)&TelevendInBufferPoint);
	}        
	//确保在NAYAX_WAIT_FLOW_PULSE状态下进入超时判断
	if (ucNayaxWaitLabel==NAYAX_WAIT_FLOW_PULSE || proccessStatus==FALSE)
	{
		//NAYAX_WAIT_RESET状态下一直等待，没有超时
		if (ucNayaxWaitLabel!=NAYAX_WAIT_RESET ||TelevendInBufferPoint.QueueLen>0)
		{
			ui16TCROverTimeIndex++;
			if (ui16TCROverTimeIndex>=ui16TCROverTimeCount || ucIsFoundReset)
			{
				ClearQueue((typQueuePoint *)&TelevendCommandBufferPoint);
        ClearQueue((typQueuePoint *)&TelevendInBufferPoint);
#ifdef DEBUG_TELEVEND
				printf("No response for process: %02x\r\n",ucNayaxWaitLabel);
#endif
				//增加脉冲检测和判断的功能，交易成功后的通讯超时，进入等待脉冲的步骤
				if(ui16CurrentAdBluePulses>0 && ucNayaxWaitLabel!=NAYAX_WAIT_FLOW_PULSE)
				{
#ifdef DEBUG_TELEVEND
					printf("Find pulse,go to wait pulse! \r\n");
#endif
					ui16TCROverTimeCount=ui16AdBlueFlowDelayCount;
					ui16TCROverTimeIndex=0;
					ucCommand=NAYAX_SEND_ALIVE;
					ucNayaxWaitLabel=NAYAX_WAIT_FLOW_PULSE;
					ucTelevendCommandWaitIndex=0;
					AddDataToQueue(ucCommand, (typQueuePoint *)&TelevendCommandBufferPoint,(uint8_t *)&TelevendCommandBuffer);
				}
				else
				{
#ifdef DEBUG_TELEVEND
					printf("OverTime,go to reset!\r\n");
#endif
          ucCurrentAdBlueLtrIndex=0;
					ResetNayaxUnit();
				}
			}
		}
	}

}

