#include "stm32f429.h"
#include "system.h"

static volatile uint32_t g_ms_ticks = 0;

void SysTick_Handler(void)
{
    g_ms_ticks++;
}

void system_clock_config_180mhz(void)
{
    RCC_CR |= (1U << 16);
    while ((RCC_CR & (1U << 17)) == 0U) {
    }

    RCC_PLLCFGR = (8U << 0) | (360U << 6) | (((uint32_t)0U) << 16) | (7U << 24) | (1U << 22);
    RCC_CR |= (1U << 24);
    while ((RCC_CR & (1U << 25)) == 0U) {
    }

    /* FLASH ACR latency etc. */
    (*(volatile uint32_t*)(FLASH_REG_BASE + 0x00UL)) = 0x00000705U;

    RCC_CFGR &= ~(3U << 0);
    RCC_CFGR |= (2U << 0);
    while (((RCC_CFGR >> 2) & 0x3U) != 2U) {
    }
}

void systick_init(uint32_t ticks_per_ms)
{
    SYST_RVR = ticks_per_ms - 1U;
    SYST_CVR = 0U;
    SYST_CSR = 7U;
}

void delay_ms(uint32_t ms)
{
    uint32_t target = g_ms_ticks + ms;
    while (g_ms_ticks < target) {
    }
}
