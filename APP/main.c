#include "gd32f30x.h"
#include "systick.h"
#include "master_mcu.h"
#include "aux_mcu.h"
#include "platform.h"
#include <stdio.h>
//#include "printf.h"

union global_vars_t {
    struct master_global_vars_t  master_glob;
    struct aux_global_vars_t     aux_glob;
};

static union global_vars_t glob_instance;

int main(void)
{
//    if (platform_is_master_mcu())
//        return master_mcu_main(&glob_instance.master_glob);
//    else
//        return aux_mcu_main(&glob_instance.aux_glob);
    SystemInit();
	  
    master_mcu_main(&glob_instance.master_glob);
//    DebugUARTInit(115200U);
//    printf("hello!");
    while(1){
    }
}
