/**
 * @file stm32f4xx.h
 * @brief Standalone Register Definitions for STM32F446xx Bare-Metal Compilation
 * (C) 2026 Sherifred Singh. Production Engineering Reference.
 */

#ifndef STM32F4XX_H
#define STM32F4XX_H

#include <stdint.h>

#ifndef __IO
#define __IO volatile
#endif

/* Flash Register Definitions (RM0390) */
typedef struct {
    volatile uint32_t ACR;
    volatile uint32_t KEYR;
    volatile uint32_t OPTKEYR;
    volatile uint32_t SR;
    volatile uint32_t CR;
    volatile uint32_t OPTCR;
    volatile uint32_t OPTCR1;
} FLASH_TypeDef;

#define FLASH_BASE       (0x40023C00UL)
#define FLASH            ((FLASH_TypeDef *)FLASH_BASE)

#define FLASH_CR_PG        (1U << 0)
#define FLASH_CR_SER       (1U << 1)
#define FLASH_CR_MER       (1U << 2)
#define FLASH_CR_SNB_Pos   (3U)
#define FLASH_CR_SNB_Msk   (0x1FU << FLASH_CR_SNB_Pos)
#define FLASH_CR_SNB       FLASH_CR_SNB_Msk
#define FLASH_CR_PSIZE_Pos (8U)
#define FLASH_CR_PSIZE_Msk (0x3U << FLASH_CR_PSIZE_Pos)
#define FLASH_CR_PSIZE     FLASH_CR_PSIZE_Msk
#define FLASH_CR_PSIZE_0   (0x1U << FLASH_CR_PSIZE_Pos)
#define FLASH_CR_PSIZE_1   (0x2U << FLASH_CR_PSIZE_Pos)
#define FLASH_CR_STRT      (1U << 16)
#define FLASH_CR_LOCK      (1U << 31)

#define FLASH_SR_EOP       (1U << 0)
#define FLASH_SR_OPERR     (1U << 1)
#define FLASH_SR_SOP       (1U << 1)
#define FLASH_SR_WRPERR    (1U << 4)
#define FLASH_SR_PGAERR    (1U << 5)
#define FLASH_SR_PGPERR    (1U << 6)
#define FLASH_SR_PGSERR    (1U << 7)
#define FLASH_SR_RDERR     (1U << 8)
#define FLASH_SR_BSY       (1U << 16)

/* ARM Cortex-M4 Core Peripherals */
typedef struct {
    volatile uint32_t CPUID;
    volatile uint32_t ICSR;
    volatile uint32_t VTOR;
    volatile uint32_t AIRCR;
    volatile uint32_t SCR;
    volatile uint32_t CCR;
    volatile uint8_t  SHP[12];
    volatile uint32_t SHCSR;
    volatile uint32_t CFSR;
} SCB_TypeDef;

#define SCB_BASE         (0xE000ED00UL)
#define SCB              ((SCB_TypeDef *)SCB_BASE)

typedef struct {
    volatile uint32_t CTRL;
    volatile uint32_t LOAD;
    volatile uint32_t VAL;
    volatile uint32_t CALIB;
} SysTick_TypeDef;

#define SysTick_BASE     (0xE000E010UL)
#define SysTick          ((SysTick_TypeDef *)SysTick_BASE)

typedef struct {
    volatile uint32_t ISER[8U];
    uint32_t RESERVED0[24U];
    volatile uint32_t ICER[8U];
    uint32_t RSERVED1[24U];
    volatile uint32_t ISPR[8U];
    uint32_t RESERVED2[24U];
    volatile uint32_t ICPR[8U];
    uint32_t RESERVED3[24U];
    volatile uint32_t IABR[8U];
    uint32_t RESERVED4[56U];
    volatile uint8_t  IP[240U];
} NVIC_TypeDef;

#define NVIC_BASE        (0xE000E100UL)
#define NVIC             ((NVIC_TypeDef *)NVIC_BASE)

/* ARM Intrinsics */
#if defined(__GNUC__)
static inline void __disable_irq(void) {
    __asm volatile ("cpsid i" : : : "memory");
}
static inline void __set_MSP(uint32_t topOfMainStack) {
    __asm volatile ("msr msp, %0" : : "r" (topOfMainStack) : );
}
#endif

#endif /* STM32F4XX_H */
