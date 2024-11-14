#include "wk2124.h"

void Wk2124_SpiInit()
{
	spi_parameter_struct spi_init_struct;
	rcu_periph_clock_enable(RCU_SPI1);
	
	//RST
	gpio_init(WK2124_PORT, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, WK2124_RST_PIN);
	gpio_bit_set(WK2124_PORT, WK2124_RST_PIN);
	//IRQ
	gpio_init(WK2124_PORT, GPIO_MODE_IPU, GPIO_OSPEED_50MHZ, WK2124_IRQ_PIN);
	nvic_irq_enable(EXTI10_15_IRQn,2,2);
	gpio_exti_source_select(GPIO_PORT_SOURCE_GPIOE,GPIO_PIN_SOURCE_11);
	exti_init(EXTI_11, EXTI_INTERRUPT, EXTI_TRIG_FALLING);
	exti_interrupt_flag_clear(EXTI_11);	

	//SPI
	gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_13);//SCK
	gpio_init(GPIOB, GPIO_MODE_AF_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_15);////MOSI
	gpio_init(GPIOB, GPIO_MODE_IN_FLOATING, GPIO_OSPEED_50MHZ, GPIO_PIN_14);//MISO
	gpio_init(GPIOB, GPIO_MODE_OUT_PP, GPIO_OSPEED_50MHZ, GPIO_PIN_12);//NSS

	spi_init_struct.trans_mode           = SPI_TRANSMODE_FULLDUPLEX;
	spi_init_struct.device_mode          = SPI_MASTER;
	spi_init_struct.frame_size           = SPI_FRAMESIZE_8BIT;
	spi_init_struct.clock_polarity_phase = SPI_CK_PL_LOW_PH_1EDGE;
	spi_init_struct.nss                  = SPI_NSS_SOFT;
	spi_init_struct.prescale             = SPI_PSC_8;
	spi_init_struct.endian               = SPI_ENDIAN_MSB;
	spi_init(SPI1, &spi_init_struct);

	spi_enable(SPI1);	
	gpio_bit_set(GPIOB,GPIO_PIN_12);
}

uint8_t SPI_ReadWriteByte(uint8_t TxData)
{		
	int retry=0;				 	
	while (spi_i2s_flag_get(SPI1, SPI_FLAG_TBE) == RESET) //检查指定的SPI标志位设置与否:发送缓存空标志位
	{
		retry++;
		if(retry>200)return 0;
	}			  
	spi_i2s_data_transmit(SPI1, TxData); //通过外设SPIx发送一个数据
	retry=0;
	while (spi_i2s_flag_get(SPI1, SPI_FLAG_RBNE) == RESET)//检查指定的SPI标志位设置与否:接受缓存非空标志位
	{
		retry++;
		if(retry>200)return 0;
	}	  						    
	return spi_i2s_data_receive(SPI1); //返回通过SPIx最近接收的数据					    
}


void SPI_CS_L(void)
{
	gpio_bit_reset(GPIOB,GPIO_PIN_12);
}

void SPI_CS_H(void)
{
	gpio_bit_set(GPIOB,GPIO_PIN_12);
}

void WkWriteGReg(unsigned char greg,unsigned char dat)
{	 
	uint8_t cmd;
	cmd=0|greg;
	SPI_CS_L();//拉低cs信号
	SPI_ReadWriteByte(cmd);	//写指令，对于指令的构成见数据手册
	SPI_ReadWriteByte(dat);//写数据
	SPI_CS_H();//拉高cs信号
}
uint8_t WkReadGReg(unsigned char greg)
{	 
	uint8_t cmd,rec;
	cmd=0x40|greg;
	SPI_CS_L();//拉低cs信号
	SPI_ReadWriteByte(cmd);	//写指令，对于指令的构成见数据手册
	rec=SPI_ReadWriteByte(0);//写数据
	SPI_CS_H();//拉高cs信号							
	return rec;
}
void WkWriteSReg(uint8_t port,uint8_t sreg,uint8_t dat)
{	 
	uint8_t cmd;
	cmd=0x0|((port-1)<<4)|sreg;
	SPI_CS_L();//拉低cs信号
	SPI_ReadWriteByte(cmd);	//写指令，对于指令的构成见数据手册
	SPI_ReadWriteByte(dat);//写数据
	SPI_CS_H();//拉高cs信号
}
uint8_t WkReadSReg(uint8_t port,uint8_t sreg)
{	 
	uint8_t cmd,rec;
	cmd=0x40|((port-1)<<4)|sreg;
	SPI_CS_L();//拉低cs信号
	SPI_ReadWriteByte(cmd);	//写指令，对于指令的构成见数据手册
	rec=SPI_ReadWriteByte(0);//写数据
	SPI_CS_H();	//拉高cs信号							
	return rec;
}
void WkWriteSFifo(uint8_t port,uint8_t *dat,int num)
{	 
	 uint8_t cmd;
	 int i;
	 cmd=0x80|((port-1)<<4);
	 if(num>0)
	 {
			 SPI_CS_L();//拉低cs信号
			 SPI_ReadWriteByte(cmd); //写指令,对于指令构成见数据手册
			 for(i=0;i<num;i++)
			 {
				 SPI_ReadWriteByte( *(dat+i));//写数据
			 }
			 SPI_CS_H();//拉高cs信号
   }
}
void WkReadSFifo(uint8_t port,uint8_t *rec,int num)
{
		uint8_t cmd;
		int n;
	  cmd=0xc0|((port-1)<<4);
		if(num>0)
		{
				SPI_CS_L();//拉低cs信号
				SPI_ReadWriteByte(cmd);
				for(n=0;n<num;n++)
				{	
					*(rec+n)=SPI_ReadWriteByte(0);	
				}
				SPI_CS_H();//拉高cs信号
	  }
}


int Wk2xxxTxChars(uint8_t port,int len,uint8_t *sendbuf)
{
#if 0
	WkWriteSFifo(port,sendbuf,len);//通过fifo方式发送数据
	return 0;
#else
	int num=len;
	for(num=0;num<len;num++)
	{
		WkWriteSReg(port,WK2XXX_FDAT,*(sendbuf+num));
	}
	return 0;
#endif	
}

int fputc(int ch, FILE *f)
{
	if(runConfig.IsDebugMode)
	{
		WkWriteSReg(DEBUG_PORT,WK2XXX_FDAT,(uint8_t)ch);
		return ch;
	}
}

void StartBar(const uint8_t *ch)
{
	uint8_t i,n;
	n=strlen(ch);
	for(i=0;i<(BARLEN-n)/2;i++)
	{
		printf("*");
	}
	printf("%s",ch);
	for(i=0;i<(BARLEN-n)/2;i++)
	{
		printf("*");
	}
	printf("\r\n");
}
void EndBar()
{
	uint8_t i;
	for(i=0;i<BARLEN;i++)
	{
		printf("*");
	}
	printf("\r\n");
}

int Wk2xxxRxChars(uint8_t port,uint8_t *recbuf)
{
	uint8_t  fsr=0,rfcnt=0,rfcnt2=0,sifr=0;
  int len=0;
	sifr=WkReadSReg(port,WK2XXX_SIFR);

		if((sifr&WK2XXX_RFTRIG_INT)||(sifr&WK2XXX_RXOVT_INT))//有接收中断和接收超时中断
	{ 
		fsr  =WkReadSReg(port,WK2XXX_FSR);
		rfcnt=WkReadSReg(port,WK2XXX_RFCNT);
		rfcnt2=WkReadSReg(port,WK2XXX_RFCNT);
		//printf("rfcnt=0x%x.\n",rfcnt);
		/*判断fifo中数据个数*/
		if(fsr& WK2XXX_RDAT)
		{ 
			if(!(rfcnt2>=rfcnt))
			{
				rfcnt=rfcnt2;
			}
			len=(rfcnt==0)?256:rfcnt;
		}
	#if 1
		WkReadSFifo(port,recbuf,len);
	#else
		for(n=0;n<len;n++)
		 *(recbuf+n)=WkReadSReg(port,WK2XXX_FDAT);
	#endif	
		return len;
	}
	else
	{
		return len;
	}
}

//函数功能：初始化子串口
void WkUartInit(uint8_t port)
{
	uint8_t gena,grst,gier,sier,scr;
	//使能子串口时钟
	gena=WkReadGReg(WK2XXX_GENA);
	gena=gena|(1<<(port-1));
	WkWriteGReg(WK2XXX_GENA,gena);
	//软件复位子串口
	grst=WkReadGReg(WK2XXX_GRST);
	grst=grst|(1<<(port-1));
	WkWriteGReg(WK2XXX_GRST,grst);
	//使能串口总中断
	gier=WkReadGReg(WK2XXX_GIER);
	gier=gier|(1<<(port-1));
	WkWriteGReg(WK2XXX_GIER,gier);
	//使能子串口接收触点中断和超时中断
	sier=WkReadSReg(port,WK2XXX_SIER); 
	sier |= WK2XXX_RFTRIG_IEN|WK2XXX_RXOUT_IEN;
	WkWriteSReg(port,WK2XXX_SIER,sier);
	//初始化FIFO和设置固定中断触点
	WkWriteSReg(port,WK2XXX_FCR,0XFF);
	//设置任意中断触点，如果下面的设置有效，
	//那么上面FCR寄存器中断的固定中断触点将失效
	WkWriteSReg(port,WK2XXX_SPAGE,1);//切换到page1
	if(port == DAM_PORT)
	{
		//20241016 修改DAM传感器命令及传感器接口
//		WkWriteSReg(port,WK2XXX_RFTL,0X0B);//设置接收触点为11个字节
		WkWriteSReg(port,WK2XXX_RFTL,0X0D);//设置接收触点为13个字节
	}
	else
	{
		WkWriteSReg(port,WK2XXX_RFTL,0X08);//设置接收触点为8个字节
	}
	WkWriteSReg(port,WK2XXX_TFTL,0X01);//设置发送触点为1个字节
	WkWriteSReg(port,WK2XXX_SPAGE,0);//切换到page0 
	//使能子串口的发送和接收使能
	scr=WkReadSReg(port,WK2XXX_SCR); 
	if(port == DEBUG_PORT)
	{
		scr|=WK2XXX_TXEN;
	}
	else
	{
		scr|=WK2XXX_TXEN|WK2XXX_RXEN;
	}
	WkWriteSReg(port,WK2XXX_SCR,scr);		  
}

//函数功能：设置子串口波特率函数、此函数中波特率的匹配值是根据11.0592Mhz下的外部晶振计算的
uint8_t WkUartSetBaud(uint8_t port,uint32_t baudrate)
{  
	uint32_t temp,freq;
	uint8_t scr;
	uint8_t baud1,baud0,pres;
	freq=WK2XXX_FREQ_CLK;/*芯片外部时钟频率*/
	if(freq>=(baudrate*16))
	{
		temp=(freq)/(baudrate*16);
		temp=temp-1;
		baud1=(uint8_t)((temp>>8)&0xff);
		baud0=(uint8_t)(temp&0xff);
		temp=(((freq%(baudrate*16))*100)/(baudrate));
		pres=(temp+100/2)/100;
		
//		printf("Wk_SetBaud---freq:%d,baudrate:%d\n",freq,baudrate);
//		printf("Wk_SetBaud---baud1:%x,baud0:%x,pres:%x\n",baud1,baud0,pres);
		//关掉子串口收发使能
		scr=WkReadSReg(port,WK2XXX_SCR); 
		WkWriteSReg(port,WK2XXX_SCR,0);
		//设置波特率相关寄存器
		WkWriteSReg(port,WK2XXX_SPAGE,1);//切换到page1
		WkWriteSReg(port,WK2XXX_BAUD1,baud1);
		WkWriteSReg(port,WK2XXX_BAUD0,baud0);
		WkWriteSReg(port,WK2XXX_PRES,pres);
		WkWriteSReg(port,WK2XXX_SPAGE,0);//切换到page0 
		//使能子串口收发使能
		WkWriteSReg(port,WK2XXX_SCR,scr);
		return 0;
	}
	else
	{
//		printf("Wk_SetBaud error！！！！\n");
		return 1;
	}
}

void Wk2xxxDeInit(uint8_t port)
{
	uint8_t gena,grst,gier;
	//关闭子串口总时钟
	gena=WkReadGReg(WK2XXX_GENA);
	gena=gena&(~(1<<(port-1)));
	WkWriteGReg(WK2XXX_GENA,gena);
	//使能子串口总中断
	gier=WkReadGReg(WK2XXX_GIER);
	gier=gier&(~(1<<(port-1)));
	WkWriteGReg(WK2XXX_GIER,gier);
	//软件复位子串口
	grst=WkReadGReg(WK2XXX_GRST);
	grst=grst|(1<<(port-1));
	WkWriteGReg(WK2XXX_GRST,grst);
}

void Wk2124Init()//初始化WK2124
{
	Wk2124_SpiInit();
	
	Wk2xxxDeInit(DAM_PORT);
	Wk2xxxDeInit(SWIPE_CARD_PORT);
	Wk2xxxDeInit(DEBUG_PORT);
	Wk2xxxDeInit(RESERV_PORT);
	//初始化子串口
	WkUartInit(DAM_PORT);
	WkUartInit(SWIPE_CARD_PORT);
	WkUartInit(DEBUG_PORT);
//	WkUartInit(RESERV_PORT);
	//设置子串口波特率
	WkUartSetBaud(DAM_PORT,9600);
	WkUartSetBaud(SWIPE_CARD_PORT,115200);
	WkUartSetBaud(DEBUG_PORT,115200);
//	WkUartSetBaud(RESERV_PORT,115200);
}

//函数功能:数据处理。本函数主要实现把接收的数据
uint8_t WkUartProcess(void)
{ 
	uint8_t i=0,temp,rxlen=0;
	uint8_t gifr,rxbuf[260];
	gifr=WkReadGReg(WK2XXX_GIFR);
	do{
		if(gifr & WK2XXX_UT1INT)//判断子串口1是否有中断    /*数据处理*/
		{ 
			ReceiveLen=Wk2xxxRxChars(DAM_PORT,DAMInBuffer);//一次接收的数据不会超过256Byte
		}
		if(gifr & WK2XXX_UT2INT)
		{
			rxlen=Wk2xxxRxChars(SWIPE_CARD_PORT,rxbuf);
		}
		if(gifr & WK2XXX_UT3INT)
		{
			rxlen=Wk2xxxRxChars(DEBUG_PORT,rxbuf);
		}
		if(gifr & WK2XXX_UT4INT)
		{
			rxlen=Wk2xxxRxChars(RESERV_PORT,rxbuf);
		}
		
		gifr=WkReadGReg(WK2XXX_GIFR);
	}while(gifr&0x0f);
	return gifr;
}
