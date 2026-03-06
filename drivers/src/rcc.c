#include "stm32f429.h"
#include "rcc.h"

void rcc_enable_gpio_clocks(void)
{
    RCC_AHB1ENR |= (1U << 0) | (1U << 2) | (1U << 3) | (1U << 5) | (1U << 6);
}

void rcc_enable_adc1_clock(void)
{
    RCC_APB2ENR |= (1U << 8);
}

void rcc_enable_spi5_clock(void)
{
    RCC_APB2ENR |= (1U << 20);
}
