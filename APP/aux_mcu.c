#include "aux_mcu.h"

void SlaveSoftwareInit()
{
	SlaveInBufferPoint.Head = 0;
	SlaveInBufferPoint.Tail = 0;
	SlaveInBufferPoint.QueueLen = 0;
	SlaveInBufferPoint.Len = IN_BUFFER_LENGTH;
	
	 IsGroup1Ready = 0;
	 WaterPressureSensor_Group1 = 0;
	 AirPressureSensor_Group1 = 0;
	 SuctionSensor_Group1 = 0;
	 WaterPressureSensor_Group2 = 0;
	 AirPressureSensor_Group2 = 0;
	 SuctionSensor_Group2 = 0;
	
	ucPrintDebugFlag = 0;
	ucProcessSPIDataFlag = 0;
	ucQueryDAMFlag = 0;
}

void aux_mcu_main()
{
	TIMx_Init();
	Slave_IO_Init();
	debug_uartx_init();
	SlaveSoftwareInit();
	
	for(;;)
	{		
		uint32_t i;
		if(ucPrintDebugFlag)
		{
			ucPrintDebugFlag = 0;
			printf("%s\r\n",SlaveInBuffer);
			MemorySet((uint8_t *)&SlaveInBuffer,0,IN_BUFFER_LENGTH);
			ClearQueue((typQueuePoint *)&SlaveInBufferPoint);
		}
		if(ucProcessSPIDataFlag)
		{
			
		}
		if(ucQueryDAMFlag)
		{
			
		}
		//printf("This is slave test\r\n");
		gpio_bit_write(GPIOB, GPIO_PIN_7,(1-gpio_output_bit_get(GPIOB, GPIO_PIN_7)));
		RequestData(5);
//		for(i=0;i<600000;i++);

	}
}
