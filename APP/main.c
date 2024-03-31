#include "gd32f30x.h"
#include "systick.h"
#include "master_mcu.h"
#include "aux_mcu.h"
#include "platform.h"
#include <stdio.h>
//#include "printf.h"

int main(void)
{
    SystemInit();	  
    master_mcu_main();
    while(1){ }
}
