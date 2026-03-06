#include "stm32f429.h"
#include "spi.h"

void spi5_init(void)
{
    SPI5_CR1 = 0U;
    SPI5_CR1 |= (1U << 2);  /* MSTR */
    SPI5_CR1 |= (3U << 3);  /* BR fPCLK/16 */
    SPI5_CR1 |= (1U << 8) | (1U << 9); /* SSI SSM */
    SPI5_CR1 |= (1U << 6);  /* SPE */
}

void spi5_write_u8(uint8_t data)
{
    while ((SPI5_SR & (1U << 1)) == 0U) {
    }
    *((volatile uint8_t*)&SPI5_DR) = data;
    while (SPI5_SR & (1U << 7)) {
    }
}
