/* Platform functionalities. */
#ifndef __MCI2_PLATFORM_H__
#define __MCI2_PLATFORM_H__

// Product ID
#define PRODUCT_ID_MASTER                   (uint32_t)0x46455633    //GD32F303VET6
#define PRODUCT_ID_SLAVE                    (uint32_t)0x46425233    //GD32F303RBT6
#define PRODUCT_ID_ADDR                     (uint32_t *)(FMC_BASE + 0x0100)     //FMC_PID
#define UINQUE_ID_H_ADDR                     (uint32_t *)(0x1FFFF7F0)
#define UINQUE_ID_M_ADDR                     (uint32_t *)(0x1FFFF7EC)
#define UINQUE_ID_L_ADDR                     (uint32_t *)(0x1FFFF7E8)

#endif /*__MCI2_PLATFORM_H__ */
