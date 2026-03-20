/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>

/* Register definitions ------------------------------------------------------*/
#define RCC_BASE              0x40023800
#define RCC                   ((volatile struct RCC_TypeDef *)RCC_BASE)

struct RCC_TypeDef {
  volatile uint32_t CR;          /*!< RCC clock control register,                                  Address offset: 0x00 */
  volatile uint32_t PLLCFGR;     /*!< RCC PLL configuration register,                               Address offset: 0x04 */
  volatile uint32_t CFGR;        /*!< RCC clock configuration register,                             Address offset: 0x08 */
  volatile uint32_t CIR;         /*!< RCC clock interrupt register,                                Address offset: 0x0C */
  volatile uint32_t AHB1RSTR;    /*!< RCC AHB1 peripheral reset register,                          Address offset: 0x10 */
  volatile uint32_t AHB2RSTR;    /*!< RCC AHB2 peripheral reset register,                          Address offset: 0x14 */
  volatile uint32_t AHB3RSTR;    /*!< RCC AHB3 peripheral reset register,                          Address offset: 0x18 */
  uint32_t      RESERVED0;  /*!< Reserved, 0x1C                                                       */
  volatile uint32_t APB1RSTR;    /*!< RCC APB1 peripheral reset register,                          Address offset: 0x20 */
  volatile uint32_t APB2RSTR;    /*!< RCC APB2 peripheral reset register,                          Address offset: 0x24 */
  uint32_t      RESERVED1[2]; /*!< Reserved, 0x28-0x2C                                                */
  volatile uint32_t AHB1ENR;     /*!< RCC AHB1 peripheral clock register,                         Address offset: 0x30 */
  volatile uint32_t AHB2ENR;     /*!< RCC AHB2 peripheral clock register,                         Address offset: 0x34 */
  volatile uint32_t AHB3ENR;     /*!< RCC AHB3 peripheral clock register,                         Address offset: 0x38 */
  uint32_t      RESERVED2;  /*!< Reserved, 0x3C                                                       */
  volatile uint32_t APB1ENR;     /*!< RCC APB1 peripheral clock register,                         Address offset: 0x40 */
  volatile uint32_t APB2ENR;     /*!< RCC APB2 peripheral clock register,                         Address offset: 0x44 */
  uint32_t      RESERVED3[2]; /*!< Reserved, 0x48-0x4C                                                */
  volatile uint32_t AHB1LPENR;   /*!< RCC AHB1 peripheral clock enable in low power mode register, Address offset: 0x50 */
  volatile uint32_t AHB2LPENR;   /*!< RCC AHB2 peripheral clock enable in low power mode register, Address offset: 0x54 */
  volatile uint32_t AHB3LPENR;   /*!< RCC AHB3 peripheral clock enable in low power mode register, Address offset: 0x58 */
  uint32_t      RESERVED4;  /*!< Reserved, 0x5C                                                       */
  volatile uint32_t APB1LPENR;   /*!< RCC APB1 peripheral clock enable in low power mode register, Address offset: 0x60 */
  volatile uint32_t APB2LPENR;   /*!< RCC APB2 peripheral clock enable in low power mode register, Address offset: 0x64 */
  uint32_t      RESERVED5[2]; /*!< Reserved, 0x68-0x6C                                                */
  volatile uint32_t BDCR;        /*!< RCC Backup domain control register,                          Address offset: 0x70 */
  volatile uint32_t CSR;         /*!< RCC clock control & status register,                         Address offset: 0x74 */
  uint32_t      RESERVED6[2]; /*!< Reserved, 0x78-0x7C                                                */
  volatile uint32_t SSCGR;       /*!< RCC spread spectrum clock generation register,               Address offset: 0x80 */
  volatile uint32_t PLLI2SCFGR;  /*!< RCC PLLI2S configuration register,                          Address offset: 0x84 */
  uint32_t      RESERVED7[1]; /*!< Reserved, 0x88                                                       */
  volatile uint32_t DCKCFGR;     /*!< RCC Dedicated Clocks configuration register,                Address offset: 0x8C */
};

#define RCC_CR_HSEON          (1 << 16)
#define RCC_CR_HSERDY         (1 << 17)
#define RCC_CR_PLLON          (1 << 24)
#define RCC_CR_PLLRDY         (1 << 25)

#define RCC_PLLCFGR_PLLSRC_HSE (1 << 22)
#define RCC_PLLCFGR_PLLM_Pos  0
#define RCC_PLLCFGR_PLLN_Pos  6
#define RCC_PLLCFGR_PLLP_0    (1 << 16)
#define RCC_PLLCFGR_PLLQ_Pos  24

#define RCC_CFGR_SW_PLL       (2 << 0)
#define RCC_CFGR_SWS          (3 << 2)
#define RCC_CFGR_SWS_PLL      (2 << 2)
#define RCC_CFGR_HPRE_DIV1    (0 << 4)
#define RCC_CFGR_PPRE1_DIV4   (5 << 10)
#define RCC_CFGR_PPRE2_DIV2   (4 << 13)

#define RCC_AHB1ENR_GPIOCEN   (1 << 2)
#define RCC_AHB1ENR_GPIOBEN   (1 << 1)
#define RCC_AHB1ENR_GPIODEN   (1 << 3)
#define RCC_AHB1ENR_GPIOEEN   (1 << 4)
#define RCC_AHB1ENR_GPIOAEN   (1 << 0)

#define RCC_APB2ENR_USART1EN  (1 << 4)

#define GPIOA_BASE            0x40020000
#define GPIOB_BASE            0x40020400
#define GPIOC_BASE            0x40020800
#define GPIOD_BASE            0x40020C00
#define GPIOE_BASE            0x40021000

#define GPIOA                 ((volatile struct GPIO_TypeDef *)GPIOA_BASE)
#define GPIOB                 ((volatile struct GPIO_TypeDef *)GPIOB_BASE)
#define GPIOC                 ((volatile struct GPIO_TypeDef *)GPIOC_BASE)
#define GPIOD                 ((volatile struct GPIO_TypeDef *)GPIOD_BASE)
#define GPIOE                 ((volatile struct GPIO_TypeDef *)GPIOE_BASE)

struct GPIO_TypeDef {
  volatile uint32_t MODER;       /*!< GPIO port mode register,                                     Address offset: 0x00 */
  volatile uint32_t OTYPER;      /*!< GPIO port output type register,                              Address offset: 0x04 */
  volatile uint32_t OSPEEDR;     /*!< GPIO port output speed register,                             Address offset: 0x08 */
  volatile uint32_t PUPDR;       /*!< GPIO port pull-up/pull-down register,                        Address offset: 0x0C */
  volatile uint32_t IDR;         /*!< GPIO port input data register,                               Address offset: 0x10 */
  volatile uint32_t ODR;         /*!< GPIO port output data register,                              Address offset: 0x14 */
  volatile uint32_t BSRR;        /*!< GPIO port bit set/reset register,                            Address offset: 0x18 */
  volatile uint32_t LCKR;        /*!< GPIO port configuration lock register,                       Address offset: 0x1C */
  volatile uint32_t AFR[2];      /*!< GPIO alternate function registers,                           Address offset: 0x20-0x24 */
};

#define GPIO_MODER_MODER0_0   (1 << 0)
#define GPIO_MODER_MODER1_0   (1 << 2)
#define GPIO_MODER_MODER2_0   (1 << 4)
#define GPIO_MODER_MODER3_0   (1 << 6)
#define GPIO_MODER_MODER4_0   (1 << 8)
#define GPIO_MODER_MODER5_0   (1 << 10)
#define GPIO_MODER_MODER6_0   (1 << 12)
#define GPIO_MODER_MODER7_0   (1 << 14)
#define GPIO_MODER_MODER8_0   (1 << 16)
#define GPIO_MODER_MODER9_0   (1 << 18)
#define GPIO_MODER_MODER10_0  (1 << 20)
#define GPIO_MODER_MODER11_0  (1 << 22)
#define GPIO_MODER_MODER12_0  (1 << 24)
#define GPIO_MODER_MODER13_0  (1 << 26)
#define GPIO_MODER_MODER14_0  (1 << 28)
#define GPIO_MODER_MODER15_0  (1 << 30)

#define GPIO_MODER_MODER0_1   (2 << 0)
#define GPIO_MODER_MODER1_1   (2 << 2)
#define GPIO_MODER_MODER2_1   (2 << 4)
#define GPIO_MODER_MODER3_1   (2 << 6)
#define GPIO_MODER_MODER4_1   (2 << 8)
#define GPIO_MODER_MODER5_1   (2 << 10)
#define GPIO_MODER_MODER6_1   (2 << 12)
#define GPIO_MODER_MODER7_1   (2 << 14)
#define GPIO_MODER_MODER8_1   (2 << 16)
#define GPIO_MODER_MODER9_1   (2 << 18)
#define GPIO_MODER_MODER10_1  (2 << 20)
#define GPIO_MODER_MODER11_1  (2 << 22)
#define GPIO_MODER_MODER12_1  (2 << 24)
#define GPIO_MODER_MODER13_1  (2 << 26)
#define GPIO_MODER_MODER14_1  (2 << 28)
#define GPIO_MODER_MODER15_1  (2 << 30)

#define GPIO_MODER_MODER9     (3 << 18)
#define GPIO_MODER_MODER10    (3 << 20)
#define GPIO_MODER_MODER11    (3 << 22)
#define GPIO_MODER_MODER12    (3 << 24)
#define GPIO_MODER_MODER13    (3 << 26)
#define GPIO_MODER_MODER14    (3 << 28)
#define GPIO_MODER_MODER15    (3 << 30)

#define GPIO_OTYPER_OT_0      (1 << 0)
#define GPIO_OTYPER_OT_1      (1 << 1)
#define GPIO_OTYPER_OT_2      (1 << 2)
#define GPIO_OTYPER_OT_3      (1 << 3)
#define GPIO_OTYPER_OT_4      (1 << 4)
#define GPIO_OTYPER_OT_5      (1 << 5)
#define GPIO_OTYPER_OT_6      (1 << 6)
#define GPIO_OTYPER_OT_7      (1 << 7)
#define GPIO_OTYPER_OT_8      (1 << 8)
#define GPIO_OTYPER_OT_9      (1 << 9)
#define GPIO_OTYPER_OT_10     (1 << 10)
#define GPIO_OTYPER_OT_11     (1 << 11)
#define GPIO_OTYPER_OT_12     (1 << 12)
#define GPIO_OTYPER_OT_13     (1 << 13)
#define GPIO_OTYPER_OT_14     (1 << 14)
#define GPIO_OTYPER_OT_15     (1 << 15)

#define GPIO_OSPEEDR_OSPEED0  (3 << 0)
#define GPIO_OSPEEDR_OSPEED1  (3 << 2)
#define GPIO_OSPEEDR_OSPEED2  (3 << 4)
#define GPIO_OSPEEDR_OSPEED3  (3 << 6)
#define GPIO_OSPEEDR_OSPEED4  (3 << 8)
#define GPIO_OSPEEDR_OSPEED5  (3 << 10)
#define GPIO_OSPEEDR_OSPEED6  (3 << 12)
#define GPIO_OSPEEDR_OSPEED7  (3 << 14)
#define GPIO_OSPEEDR_OSPEED8  (3 << 16)
#define GPIO_OSPEEDR_OSPEED9  (3 << 18)
#define GPIO_OSPEEDR_OSPEED10 (3 << 20)
#define GPIO_OSPEEDR_OSPEED11 (3 << 22)
#define GPIO_OSPEEDR_OSPEED12 (3 << 24)
#define GPIO_OSPEEDR_OSPEED13 (3 << 26)
#define GPIO_OSPEEDR_OSPEED14 (3 << 28)
#define GPIO_OSPEEDR_OSPEED15 (3 << 30)

#define GPIO_PUPDR_PUPDR0     (3 << 0)
#define GPIO_PUPDR_PUPDR1     (3 << 2)
#define GPIO_PUPDR_PUPDR2     (3 << 4)
#define GPIO_PUPDR_PUPDR3     (3 << 6)
#define GPIO_PUPDR_PUPDR4     (3 << 8)
#define GPIO_PUPDR_PUPDR5     (3 << 10)
#define GPIO_PUPDR_PUPDR6     (3 << 12)
#define GPIO_PUPDR_PUPDR7     (3 << 14)
#define GPIO_PUPDR_PUPDR8     (3 << 16)
#define GPIO_PUPDR_PUPDR9     (3 << 18)
#define GPIO_PUPDR_PUPDR10    (3 << 20)
#define GPIO_PUPDR_PUPDR11    (3 << 22)
#define GPIO_PUPDR_PUPDR12    (3 << 24)
#define GPIO_PUPDR_PUPDR13    (3 << 26)
#define GPIO_PUPDR_PUPDR14    (3 << 28)
#define GPIO_PUPDR_PUPDR15    (3 << 30)

#define GPIO_AFRH_AFRH1_Pos   4
#define GPIO_AFRH_AFRH2_Pos   8

#define USART1_BASE           0x40011000
#define USART1                ((volatile struct USART_TypeDef *)USART1_BASE)

struct USART_TypeDef {
  volatile uint32_t SR;          /*!< USART Status register,                                      Address offset: 0x00 */
  volatile uint32_t DR;          /*!< USART Data register,                                        Address offset: 0x04 */
  volatile uint32_t BRR;         /*!< USART Baud rate register,                                   Address offset: 0x08 */
  volatile uint32_t CR1;         /*!< USART Control register 1,                                   Address offset: 0x0C */
  volatile uint32_t CR2;         /*!< USART Control register 2,                                   Address offset: 0x10 */
  volatile uint32_t CR3;         /*!< USART Control register 3,                                   Address offset: 0x14 */
  volatile uint32_t GTPR;        /*!< USART Guard time and prescaler register,                    Address offset: 0x18 */
};

#define USART_SR_TXE          (1 << 7)
#define USART_SR_RXNE         (1 << 5)

#define USART_CR1_TE          (1 << 3)
#define USART_CR1_RE          (1 << 2)
#define USART_CR1_UE          (1 << 13)

/* Exported functions prototypes ---------------------------------------------*/
void SystemClock_Config(void);
void GPIO_Init(void);
void USART1_Init(void);
void USART1_SendByte(uint8_t byte);
uint8_t USART1_ReceiveByte(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
