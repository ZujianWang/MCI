#include "aux_mcu.h"

void SlaveSoftwareInit()
{
	SlaveInBufferPoint.Head = 0;
	SlaveInBufferPoint.Tail = 0;
	SlaveInBufferPoint.QueueLen = 0;
	SlaveInBufferPoint.Len = IN_BUFFER_LENGTH;
	
	
	WaterPressureSensor = 0;
	AirPressureSensor = 0;
	SuctionSensor = 0;
	
	ucPrintDebugFlag = 0;
	ucProcessSPIDataFlag = 0;
	ucQueryDAMFlag = 0;
}

void aux_mcu_main()
{
	uint32_t i;
	TIMx_Init();
	Slave_IO_Init();
	SlaveSPICommunicationInit();
	debug_uartx_init();
	SlaveSoftwareInit();
	
	for(;;)
	{		
		if(ucPrintDebugFlag)
		{
			ucPrintDebugFlag = 0;
			printf("%s\r\n",SlaveInBuffer);
			ClearQueue((typQueuePoint *)&SlaveInBufferPoint);
		}
		if(ucProcessSPIDataFlag)
		{
			
		}
		if(ucQueryDAMFlag)
		{
			
		}
		printf("This is slave test\r\n");
		gpio_bit_write(GPIOB, GPIO_PIN_7,(1-gpio_output_bit_get(GPIOB, GPIO_PIN_7)));
		RequestData(50);

		
		
		
		
		
		
		
		
		
		
	}
}
