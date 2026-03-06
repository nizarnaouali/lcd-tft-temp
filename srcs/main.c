#include <stdint.h>

#include "stm32f429.h"
#include "system.h"
#include "board.h"
#include "rcc.h"
#include "gpio.h"
#include "adc.h"
#include "spi.h"
#include "lcd.h"

static void lcd_spi_gpio_init(void)
{
    /* SPI5 pins on PF7/8/9 AF5 */
    gpio_set_alt_func(GPIOF_BASE, 7U, 5U);
    gpio_set_alt_func(GPIOF_BASE, 8U, 5U);
    gpio_set_alt_func(GPIOF_BASE, 9U, 5U);
}

static char *append_int(char *p, int v)
{
    char tmp[12];
    int i = 0;

    if (v < 0) {
        *p++ = '-';
        v = -v;
    }

    if (v == 0) {
        *p++ = '0';
        return p;
    }

    while (v > 0) {
        tmp[i++] = (char)('0' + (v % 10));
        v /= 10;
    }
    while (i--) {
        *p++ = tmp[i];
    }
    return p;
}

static void format_temp(char *buf, int whole, int frac)
{
    char *p = buf;
    *p++ = 'T'; *p++ = 'e'; *p++ = 'm'; *p++ = 'p'; *p++ = ':'; *p++ = ' ';
    p = append_int(p, whole);
    *p++ = '.';
    *p++ = (char)('0' + frac);
    *p++ = ' ';
    *p++ = 'C';
    *p++ = ' ';
    *p++ = ' ';
    *p++ = ' ';
    *p = '\0';
}

int main(void)
{
    char line[24];

    system_clock_config_180mhz();
    systick_init(180000U);

    rcc_enable_gpio_clocks();
    rcc_enable_adc1_clock();
    rcc_enable_spi5_clock();

    lcd_spi_gpio_init();
    spi5_init();
    lcd_init();

    adc1_temp_sensor_init();

    lcd_fill(0x0000);
    lcd_draw_string(10, 20, "STM32F429 TEMP", 0xFFFF, 0x0000);

    while (1) {
        uint16_t raw = adc1_read_temp_raw();
        int32_t temp_x10 = adc1_raw_to_celsius_x10(raw);

        int whole = (int)(temp_x10 / 10);
        int frac = (int)(temp_x10 % 10);
        if (frac < 0) {
            frac = -frac;
        }

        format_temp(line, whole, frac);
        lcd_draw_string(10, 50, line, 0xFFE0, 0x0000);
        delay_ms(500);
    }
}
