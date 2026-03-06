#ifndef STM32F429_H
#define STM32F429_H

#include <stdint.h>

#define PERIPH_BASE            (0x40000000UL)
#define AHB1PERIPH_BASE        (PERIPH_BASE + 0x00020000UL)
#define APB1PERIPH_BASE        (PERIPH_BASE + 0x00000000UL)
#define APB2PERIPH_BASE        (PERIPH_BASE + 0x00010000UL)

#define RCC_BASE               (AHB1PERIPH_BASE + 0x3800UL)
#define GPIOA_BASE             (AHB1PERIPH_BASE + 0x0000UL)
#define GPIOC_BASE             (AHB1PERIPH_BASE + 0x0800UL)
#define GPIOD_BASE             (AHB1PERIPH_BASE + 0x0C00UL)
#define GPIOF_BASE             (AHB1PERIPH_BASE + 0x1400UL)
#define GPIOG_BASE             (AHB1PERIPH_BASE + 0x1800UL)
#define ADC1_BASE              (APB2PERIPH_BASE + 0x2000UL)
#define SPI5_BASE              (APB2PERIPH_BASE + 0x5000UL)
#define FLASH_REG_BASE         (AHB1PERIPH_BASE + 0x3C00UL)

#define SYST_CSR               (*(volatile uint32_t*)0xE000E010UL)
#define SYST_RVR               (*(volatile uint32_t*)0xE000E014UL)
#define SYST_CVR               (*(volatile uint32_t*)0xE000E018UL)

/* RCC */
#define RCC_CR                 (*(volatile uint32_t*)(RCC_BASE + 0x00UL))
#define RCC_PLLCFGR            (*(volatile uint32_t*)(RCC_BASE + 0x04UL))
#define RCC_CFGR               (*(volatile uint32_t*)(RCC_BASE + 0x08UL))
#define RCC_AHB1ENR            (*(volatile uint32_t*)(RCC_BASE + 0x30UL))
#define RCC_APB2ENR            (*(volatile uint32_t*)(RCC_BASE + 0x44UL))

/* GPIO */
#define GPIO_MODER(port)       (*(volatile uint32_t*)((port) + 0x00UL))
#define GPIO_OTYPER(port)      (*(volatile uint32_t*)((port) + 0x04UL))
#define GPIO_OSPEEDR(port)     (*(volatile uint32_t*)((port) + 0x08UL))
#define GPIO_PUPDR(port)       (*(volatile uint32_t*)((port) + 0x0CUL))
#define GPIO_IDR(port)         (*(volatile uint32_t*)((port) + 0x10UL))
#define GPIO_ODR(port)         (*(volatile uint32_t*)((port) + 0x14UL))
#define GPIO_BSRR(port)        (*(volatile uint32_t*)((port) + 0x18UL))
#define GPIO_AFRL(port)        (*(volatile uint32_t*)((port) + 0x20UL))
#define GPIO_AFRH(port)        (*(volatile uint32_t*)((port) + 0x24UL))

/* ADC */
#define ADC1_SR                (*(volatile uint32_t*)(ADC1_BASE + 0x00UL))
#define ADC1_CR1               (*(volatile uint32_t*)(ADC1_BASE + 0x04UL))
#define ADC1_CR2               (*(volatile uint32_t*)(ADC1_BASE + 0x08UL))
#define ADC1_SMPR1             (*(volatile uint32_t*)(ADC1_BASE + 0x0CUL))
#define ADC1_SQR1              (*(volatile uint32_t*)(ADC1_BASE + 0x2CUL))
#define ADC1_SQR3              (*(volatile uint32_t*)(ADC1_BASE + 0x34UL))
#define ADC1_DR                (*(volatile uint32_t*)(ADC1_BASE + 0x4CUL))
#define ADC_CCR                (*(volatile uint32_t*)(ADC1_BASE + 0x304UL))

/* SPI5 */
#define SPI5_CR1               (*(volatile uint32_t*)(SPI5_BASE + 0x00UL))
#define SPI5_CR2               (*(volatile uint32_t*)(SPI5_BASE + 0x04UL))
#define SPI5_SR                (*(volatile uint32_t*)(SPI5_BASE + 0x08UL))
#define SPI5_DR                (*(volatile uint32_t*)(SPI5_BASE + 0x0CUL))

#endif
