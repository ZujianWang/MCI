#include "gd32f30x.h"
#include "systick.h"
#include "master_mcu.h"
#include "aux_mcu.h"
#include "spi_communication.h"
#include "platform.h"
#include <stdio.h>

uint32_t mProductId;

void Init_Fwdgt()
{
	rcu_osci_on(RCU_IRC40K);
	fwdgt_write_enable();
	fwdgt_config(0xFFFU,FWDGT_PSC_DIV16);//820*2ms÷ÿ∆Ù
	fwdgt_write_disable();
	fwdgt_enable();
}

void GetProductID(uint32_t *temp_ProductId)
{
    memcpy(temp_ProductId, PRODUCT_ID_ADDR, 4);
}

int main(void)
{
	SystemInit();
	nvic_priority_group_set(NVIC_PRIGROUP_PRE2_SUB2);

	GetProductID(&mProductId);
//	SPICommunicationInit();

//	Init_Fwdgt();
	if(mProductId == PRODUCT_ID_MASTER)
	{
		master_mcu_main();
	}
	else if(mProductId == PRODUCT_ID_SLAVE)
	{
		aux_mcu_main();
	}
	else
	{
		
	}
}
