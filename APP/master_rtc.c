#include "master_rtc.h"

uint8_t month_table[12]={31,28,31,30,31,30,31,31,30,31,30,31};//平年月份的天数


void RTC_config()
{
	rcu_periph_clock_enable(RCU_BKPI); //备份区域的时钟要先使能
	rcu_periph_clock_enable(RCU_PMU);  //电源管理时钟使能
	pmu_backup_write_enable();     //使能备份域访问允许
	bkp_deinit();                  //备份域复位
	
	rcu_osci_on(RCU_LXTAL);        //使能外部低速时钟
	rcu_osci_stab_wait(RCU_LXTAL); //等待外部低速时钟稳定
	rcu_rtc_clock_config(RCU_RTCSRC_LXTAL); //时钟源选择
	
	rcu_periph_clock_enable(RCU_RTC); //使能RTC时钟
	rtc_register_sync_wait();         //等待寄存器与APB1时钟同步
	rtc_lwoff_wait();                 //等待RTC的最后一次操作完成
	rtc_interrupt_enable(RTC_INT_SECOND);//使能RTC的秒中断
	rtc_lwoff_wait();                    //等待RTC的最后一次操作完成

	rtc_prescaler_set(32767);  //设置RTC预分频值
	rtc_lwoff_wait();   //等待RTC的最后一次操作完成
}


void Master_Rtc_Init()
{
	uint8_t time[8] = {20,24,5,8,1,0,0,0};
	RTC_config();
	RTC_Set(time);
	nvic_irq_enable(RTC_IRQn, 0, 2);
	
	MemorySet((uint8_t *)&CurrentTime,0,sizeof(CurrentTime));
}

uint8_t Is_Leap_Year(uint16_t year)//判断year是否闰年
{ 
	if(year%4 == 0)
	{
		if(year%100 == 0)
		{
			if(year%400 == 0)
				return 1;
			else
				return 0;
		}
		else
		{
			return 1;
		}
	}
	else
	{
		return 0;
	}
}

//得到RTC_CNT的值并转换为日期时间
uint8_t RTC_Get(void)
{
	uint32_t timecount = 0;
	//把timecount转换为日期时间
	uint32_t temp_days;
	uint16_t temp_year = 2000;
	uint16_t temp_month;
	uint32_t temp_seconds;
	
	timecount = rtc_counter_get();//读取RTC_CNT寄存器的值
	temp_days = timecount/86400;//一天86400秒
	
	//处理天数中的整年， 
	if(temp_days>0)
	{
		while(temp_days>=365)
		{
			if(Is_Leap_Year(temp_year))
			{//如果是闰年
				if(temp_days>365)
				{
					temp_days -= 366;
				}
				else
				{
					break;
				}
			}
			else
			{
				temp_days -= 365;
			}
			temp_year++;
		}
		CurrentTime[0] = (uint8_t)(temp_year/100);
		CurrentTime[1] = temp_year%100;
		
		//剩下不足一年的，再处理整月
		temp_month = 1; //用来临时存放月份
		while(temp_days >= 28)//超过了一个月
		{ 
			if(Is_Leap_Year(temp_year) && temp_month == 2)
			{
				if(temp_days>=29)//闰年的2月是29天
				{ 
					temp_days -= 29;
				}
				else
				{
					break;
				}
			}
			else
			{
				if(temp_days >= month_table[temp_month-1])//剩余的天数是不是大于temp_month这个月整月的天数
				{
					temp_days -= month_table[temp_month-1];
				}
				else
				{
					break;
				}
			}
			temp_month++;
		}
	}

	CurrentTime[2] = temp_month;
	CurrentTime[3] = temp_days+1;
	
	//处理剩下的不足一天的秒数，时：分：秒
	temp_seconds = timecount%86400; //不足一天的秒数
	CurrentTime[5] = temp_seconds/3600;
	CurrentTime[6] = (temp_seconds%3600)/60;
	CurrentTime[7] = temp_seconds%60;
	
	return 0;
}

//将设置时间转化为秒数，给到RTC_CNT
uint8_t RTC_Set(uint8_t *time)
{
	uint32_t seccounts = 0;
	uint16_t temp_year = 2000;
	uint8_t temp_month;
	
	uint16_t year,month;
	year = time[0]*100 + time[1];
	month = time[2];
	
	if(year<1970 || year>2099)//设置的时间不合理
	{  
		return 1;
	}
	
	//整年的秒数
	while(temp_year < year)
	{
		if(Is_Leap_Year(temp_year))seccounts += 31622400; //闰年，一年的秒数
		else seccounts += 31536000;  //平年，一年的秒数
		temp_year++;
	}

	//整月的秒数
	month--;
	for(temp_month = 0; temp_month<month; temp_month++)
	{
		seccounts += (uint32_t)month_table[temp_month]*86400;
		if(Is_Leap_Year(year)&&temp_month==1)seccounts += 86400; //如果设置的年份是闰年，在二月这个月份要加多一天
	}
	
	//日、时、分、秒的处理
	seccounts += (uint32_t)(time[3]-1)*86400; //整日的秒数
	seccounts += (uint32_t)time[5]*3600;//小时
	seccounts += (uint32_t)time[6]*60;   //分
	seccounts += time[7];      //秒
	rtc_lwoff_wait();       //等待操作完成
	rtc_counter_set(seccounts);
	return 0;
}

void RTC_IRQHandler(void)
{
	uint8_t temp=1;
	if(rtc_flag_get(RTC_FLAG_SECOND) != RESET)//判断是否为秒中断
	{ 
		rtc_flag_clear(RTC_FLAG_SECOND);
		RTC_Get();
	}
	temp = 24/runConfig.ConnectCount;
	if((((CurrentTime[5]+24-runConfig.ConnectTime[0])%temp) == 0 ||
	((CurrentTime[5]+24-runConfig.ConnectTime[0])%temp) == 24) && 
	CurrentTime[6] == runConfig.ConnectTime[1] && CurrentTime[7] == 0)//指定时间签到
	{
		AddDataToQueue(Sever_SignIn,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		AddDataToQueue(Server_TelevendInfo,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		AddDataToQueue(Sever_UploadSensorData,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		IsConnectServer = TRUE;
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
		if(runConfig.Module4GContinousConnection)
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
		}
#ifdef DEBUG_MAIN		
		printf("%02d:%02d:%02d  Connecting Server SignIn\r\n",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
#endif
	}
	if(CurrentTime[5] == 0 && CurrentTime[6] == 30 && CurrentTime[7] == 0)//每天00:30:00检查更新
	{
		AddDataToQueue(Server_Remote_Begin,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
		IsConnectServer = TRUE;
		ucTCPConnectDelayCount = MODULE4G_TCP_CONNECT_DELAY;
		ucTCPReceiveCount = MODULE4G_TCP_REVEIVE_DELAY;
		if(runConfig.Module4GContinousConnection)
		{
			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
		}
		else
		{
			if(ucModule4GCommand == IDLE)
			{
				ucModule4GCommand = QPOW; 
			}
		}		
#ifdef DEBUG_MAIN				
		printf("%02d:%02d:%02d  Check Remote Version\r\n",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
#endif
	}	
	if((CurrentTime[6]%10 == 0)&&(CurrentTime[7] == 0))
	{
#ifdef DEBUG_MAIN
		printf("Time：%02d:%02d:%02d ",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
		printf("Version:%02d.%02d.%02d\r\n",ucVersionValue[0],ucVersionValue[1],ucVersionValue[2]);
#endif	
	}
//	if((CurrentTime[6]%30) == 0 && CurrentTime[7] == 0)//每30min则上传数据
//	{
//		AddDataToQueue(Sever_UploadSensorData,(typQueuePoint *)&Module4GCommandBufferPoint,(uint8_t *)&Module4GCommandBuffer);
//		if(runConfig.Module4GContinousConnection)
//		{
//			ucTCPConnectDelayIndex = ucTCPConnectDelayCount;
//		}
//		else
//		{
//			if(ucModule4GCommand == IDLE)
//			{
//				ucModule4GCommand = QPOW; 
//			}
//			IsConnectServer = TRUE;
//		}		
//#ifdef DEBUG_MAIN				
//		printf("%02d:%02d:%02d  Connecting Server UploadSensorData\r\n",CurrentTime[5],CurrentTime[6],CurrentTime[7]);
//#endif
//	}
}

