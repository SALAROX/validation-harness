/*
 * stm32f411_regs.h
 *
 * Minimal, explicit register definitions for the STM32F411 peripherals used
 * in this project (RCC, GPIOA, USART2, I2C1). Written directly from the
 * STM32F411 reference manual (RM0383) rather than pulling in CMSIS/HAL, so
 * every register access in the driver code is traceable back to the
 * datasheet/reference manual section that defines it.
 *
 * Only the bits actually used by this project are named; consult RM0383 for
 * the full register map if extending this.
 */

#ifndef STM32F411_REGS_H
#define STM32F411_REGS_H

#include <stdint.h>

#define PERIPH_BASE        0x40000000UL
#define AHB1PERIPH_BASE     (PERIPH_BASE + 0x00020000UL)
#define APB1PERIPH_BASE     (PERIPH_BASE + 0x00000000UL)

/* ---- RCC (Reset and Clock Control), RM0383 6.3 ---- */
#define RCC_BASE            (AHB1PERIPH_BASE + 0x3800UL)
typedef struct {
    volatile uint32_t CR;
    volatile uint32_t PLLCFGR;
    volatile uint32_t CFGR;
    volatile uint32_t CIR;
    volatile uint32_t AHB1RSTR;
    volatile uint32_t AHB2RSTR;
    uint32_t RESERVED0[2];
    volatile uint32_t APB1RSTR;
    volatile uint32_t APB2RSTR;
    uint32_t RESERVED1[2];
    volatile uint32_t AHB1ENR;
    volatile uint32_t AHB2ENR;
    uint32_t RESERVED2[2];
    volatile uint32_t APB1ENR;
    volatile uint32_t APB2ENR;
} RCC_TypeDef;
#define RCC ((RCC_TypeDef *)RCC_BASE)

#define RCC_AHB1ENR_GPIOAEN   (1UL << 0)
#define RCC_APB1ENR_USART2EN  (1UL << 17)
#define RCC_APB1ENR_I2C1EN    (1UL << 21)

/* ---- GPIOA, RM0383 8.4 ---- */
#define GPIOA_BASE          (AHB1PERIPH_BASE + 0x0000UL)
typedef struct {
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    volatile uint32_t LCKR;
    volatile uint32_t AFR[2]; /* AFR[0]=AFRL pins 0-7, AFR[1]=AFRH pins 8-15 */
} GPIO_TypeDef;
#define GPIOA ((GPIO_TypeDef *)GPIOA_BASE)

#define GPIOB_BASE          (AHB1PERIPH_BASE + 0x0400UL)
#define GPIOB ((GPIO_TypeDef *)GPIOB_BASE)
#define RCC_AHB1ENR_GPIOBEN   (1UL << 1)

/* ---- USART2, RM0383 19.6 ---- */
#define USART2_BASE         (APB1PERIPH_BASE + 0x4400UL)
typedef struct {
    volatile uint32_t SR;
    volatile uint32_t DR;
    volatile uint32_t BRR;
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t CR3;
    volatile uint32_t GTPR;
} USART_TypeDef;
#define USART2 ((USART_TypeDef *)USART2_BASE)

#define USART_SR_TXE   (1UL << 7)
#define USART_SR_RXNE  (1UL << 5)
#define USART_CR1_UE   (1UL << 13)
#define USART_CR1_TE   (1UL << 3)
#define USART_CR1_RE   (1UL << 2)

/* ---- I2C1, RM0383 18.6 ---- */
#define I2C1_BASE           (APB1PERIPH_BASE + 0x5400UL)
typedef struct {
    volatile uint32_t CR1;
    volatile uint32_t CR2;
    volatile uint32_t OAR1;
    volatile uint32_t OAR2;
    volatile uint32_t DR;
    volatile uint32_t SR1;
    volatile uint32_t SR2;
    volatile uint32_t CCR;
    volatile uint32_t TRISE;
    volatile uint32_t FLTR;
} I2C_TypeDef;
#define I2C1 ((I2C_TypeDef *)I2C1_BASE)

#define I2C_CR1_PE     (1UL << 0)
#define I2C_CR1_START  (1UL << 8)
#define I2C_CR1_STOP   (1UL << 9)
#define I2C_CR1_ACK    (1UL << 10)
#define I2C_SR1_SB     (1UL << 0)
#define I2C_SR1_ADDR   (1UL << 1)
#define I2C_SR1_TXE    (1UL << 7)
#define I2C_SR1_RXNE   (1UL << 6)
#define I2C_SR1_AF     (1UL << 10)  /* acknowledge failure (NACK) */

#endif /* STM32F411_REGS_H */
