#include "gd32f30x.h"

// dev board

#define dev_LED_GPIO_RCC                    RCU_GPIOC
#define dev_LED_GPIO_PORT                   GPIOC
#define dev_LED_GPIO_1_PIN                  GPIO_PIN_0
#define dev_LED_GPIO_2_PIN                  GPIO_PIN_1

// -------------MASTER

// SYNC_M
#define SYNC_MASTER_1_GPIO_RCC              RCU_GPIOC
#define SYNC_MASTER_1_GPIO_PORT             GPIOC
#define SYNC_MASTER_1_GPIO_PIN              GPIO_PIN_13
#define SYNC_MASTER_2_GPIO_RCC              RCU_GPIOA
#define SYNC_MASTER_2_GPIO_PORT             GPIOA
#define SYNC_MASTER_2_GPIO_PIN              GPIO_PIN_0

// LED
#define LED_MASTER_01_GPIO_RCC              RCU_GPIOE
#define LED_MASTER_23_GPIO_RCC              RCU_GPIOB
#define LED_MASTER_45_GPIO_RCC              RCU_GPIOC
#define LED_MASTER_01_GPIO_PORT             GPIOE
#define LED_MASTER_23_GPIO_PORT             GPIOB
#define LED_MASTER_45_GPIO_PORT             GPIOC
#define LED_MASTER_0_GPIO_PIN               GPIO_PIN_9
#define LED_MASTER_1_GPIO_PIN               GPIO_PIN_8
#define LED_MASTER_2_GPIO_PIN               GPIO_PIN_1
#define LED_MASTER_3_GPIO_PIN               GPIO_PIN_0
#define LED_MASTER_4_GPIO_PIN               GPIO_PIN_5
#define LED_MASTER_5_GPIO_PIN               GPIO_PIN_4

// 4G
#define MODULE4G_USART0_RCC                 RCU_USART0
#define MODULE4G_USART0_GPIO_RCC            RCU_GPIOA
#define MODULE4G_USART0_GPIO_PORT           GPIOA
#define MODULE4G_POWER_EN_GPIO_RCC          RCU_GPIOE
#define MODULE4G_POWER_EN_GPIO_PORT         GPIOE
#define MODULE4G_POWER_EN_GPIO_PIN          GPIO_PIN_15
#define MODULE4G_DTR_WAKEUP_GPIO_RCC        RCU_GPIOE
#define MODULE4G_DTR_WAKEUP_GPIO_PORT       GPIOE
#define MODULE4G_DTR_WAKEUP_GPIO_PIN        GPIO_PIN_10


#define MODULE4G_USART0_GPIO_TX             GPIO_PIN_9
#define MODULE4G_USART0_GPIO_RX             GPIO_PIN_10

// INTER/EXTER TEMP

// IC_Card_Reader
#define IC_Card_Reader_USART1_RCC           RCU_USART1
#define IC_Card_Reader_USART1_GPIO_RCC      RCU_GPIOA
#define IC_Card_Reader_USART1_GPIO_PORT     GPIOA
#define IC_Card_Reader_USART1_GPIO_TX       GPIO_PIN_2
#define IC_Card_Reader_USART1_GPIO_RX       GPIO_PIN_3

// LCD
#define LCD_USART2_RCC                      RCU_USART2
#define LCD_USART2_GPIO_RCC                 RCU_GPIOB
#define LCD_USART2_GPIO_PORT                GPIOB
#define LCD_USART2_GPIO_TX                  GPIO_PIN_10
#define LCD_USART2_GPIO_RX                  GPIO_PIN_11
#define LCD_POWER_EN_GPIO_RCC               RCU_GPIOD
#define LCD_POWER_EN_GPIO_PORT              GPIOD
#define LCD_POWER_EN_GPIO_PIN               GPIO_PIN_3

// PLC
#define PLC_UART3_RCC                       RCU_UART3
#define PLC_UART3_GPIO_RCC                  RCU_GPIOC
#define PLC_UART3_GPIO_PORT                 GPIOC
#define PLC_UART3_GPIO_TX                   GPIO_PIN_10
#define PLC_UART3_GPIO_RX                   GPIO_PIN_11

// Coin_Selector
#define COIN_POWER_GPIO_RCC                 RCU_GPIOB
#define COIN_POWER_GPIO_PORT                GPIOB
#define COIN_POWER_GPIO_PIN                 GPIO_PIN_5

#define COIN_UART4_RCC                      RCU_UART4
#define COIN_UART4_GPIO_TX_RCC              RCU_GPIOC
#define COIN_UART4_GPIO_RX_RCC              RCU_GPIOD
#define COIN_UART4_GPIO_TX_PORT             GPIOC
#define COIN_UART4_GPIO_RX_PORT             GPIOD
#define COIN_UART4_GPIO_TX                  GPIO_PIN_12
#define COIN_UART4_GPIO_RX                  GPIO_PIN_2

// Control Slave
#define RESET_SLAVE_GPIO_RCC                RCU_GPIOD
#define RESET_SLAVE_GPIO_PORT               GPIOD
#define RESET_SLAVE_GPIO_PIN                GPIO_PIN_4


// ------------Slave 

// SYNC_S
#define SYNC_SLAVE_2_GPIO_RCC              RCU_GPIOC
#define SYNC_SLAVE_2_GPIO_PORT             GPIOC
#define SYNC_SLAVE_2_GPIO_PIN              GPIO_PIN_13
#define SYNC_SLAVE_1_GPIO_RCC              RCU_GPIOA
#define SYNC_SLAVE_1_GPIO_PORT             GPIOA
#define SYNC_SLAVE_1_GPIO_PIN              GPIO_PIN_0

// LED
#define LED_SLAVE_GPIO_RCC                  RCU_GPIOB
#define LED_SLAVE_GPIO_PORT                 GPIOB
#define LED_SLAVE_0_GPIO_PIN                GPIO_PIN_7
#define LED_SLAVE_1_GPIO_PIN                GPIO_PIN_5
#define LED_SLAVE_2_GPIO_PIN                GPIO_PIN_6

// debug_UART
#define SLAVE_USART0_GPIO_RCC                       RCU_GPIOA
#define SLAVE_USART0_RCC                            RCU_USART0
#define SLAVE_USART0_GPIO_PORT                      GPIOA
#define SLAVE_USART0_GPIO_TX                        GPIO_PIN_9
#define SLAVE_USART0_GPIO_RX                        GPIO_PIN_10

// DAM
#define DAM_USART1_RCC                              RCU_USART1
#define DAM_USART1_GPIO_RCC                         RCU_GPIOA
#define DAM_USART1_GPIO_PORT                        GPIOA
#define DAM_USART1_GPIO_TX                          GPIO_PIN_2
#define DAM_USART1_GPIO_RX                          GPIO_PIN_3

#define DAM_DIRCTION_GPIO_RCC                       RCU_GPIOE
#define DAM_DIRCTION_GPIO_PORT                      GPIOE
#define DAM_DIRCTION_GPIO_PIN                       GPIO_PIN_7

// reverse1_UART
#define REVERSE1_USART2_RCC                        RCU_USART2
#define REVERSE1_USART2_GPIO_RCC                   RCU_GPIOB
#define REVERSE1_USART2_GPIO_PORT                  GPIOB
#define REVERSE1_USART2_GPIO_TX                    GPIO_PIN_10
#define REVERSE1_USART2_GPIO_RX                    GPIO_PIN_11

// SWC_READER
#define SWC_READER_UART3_RCC                        RCU_UART3
#define SWC_READER_UART3_GPIO_RCC                   RCU_GPIOC
#define SWC_READER_UART3_GPIO_PORT                  GPIOC
#define SWC_READER_UART3_GPIO_TX                    GPIO_PIN_10
#define SWC_READER_UART3_GPIO_RX                    GPIO_PIN_11

// reverse2_UART
#define REVERSE2_UART4_RCC                        RCU_UART4
#define REVERSE2_UART4_GPIO_TX_RCC                RCU_GPIOC
#define REVERSE2_UART4_GPIO_RX_RCC                RCU_GPIOD
#define REVERSE2_UART4_GPIO_TX_PORT               GPIOC
#define REVERSE2_UART4_GPIO_RX_PORT               GPIOD
#define REVERSE2_UART4_GPIO_TX                    GPIO_PIN_12
#define REVERSE2_UART4_GPIO_RX                    GPIO_PIN_2
