#include "stm32f429.h"
#include "board.h"
#include "gpio.h"
#include "spi.h"
#include "lcd.h"
#include "font5x7.h"
#include "system.h"

static void lcd_select(uint8_t en) { gpio_write(LCD_CS_PORT, LCD_CS_PIN, (uint8_t)!en); }
static void lcd_dc(uint8_t data)   { gpio_write(LCD_DC_PORT, LCD_DC_PIN, data); }

static void lcd_write_cmd(uint8_t cmd)
{
    lcd_select(1);
    lcd_dc(0);
    spi5_write_u8(cmd);
    lcd_select(0);
}

static void lcd_write_data(uint8_t data)
{
    lcd_select(1);
    lcd_dc(1);
    spi5_write_u8(data);
    lcd_select(0);
}

static void lcd_set_window(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
    lcd_write_cmd(0x2A);
    lcd_write_data((uint8_t)(x0 >> 8)); lcd_write_data((uint8_t)x0);
    lcd_write_data((uint8_t)(x1 >> 8)); lcd_write_data((uint8_t)x1);

    lcd_write_cmd(0x2B);
    lcd_write_data((uint8_t)(y0 >> 8)); lcd_write_data((uint8_t)y0);
    lcd_write_data((uint8_t)(y1 >> 8)); lcd_write_data((uint8_t)y1);

    lcd_write_cmd(0x2C);
}

void lcd_init(void)
{
    gpio_set_output(LCD_CS_PORT, LCD_CS_PIN);
    gpio_set_output(LCD_DC_PORT, LCD_DC_PIN);
    gpio_set_output(LCD_RST_PORT, LCD_RST_PIN);

    gpio_write(LCD_CS_PORT, LCD_CS_PIN, 1);
    gpio_write(LCD_RST_PORT, LCD_RST_PIN, 0);
    delay_ms(20);
    gpio_write(LCD_RST_PORT, LCD_RST_PIN, 1);
    delay_ms(120);

    lcd_write_cmd(0x01);
    delay_ms(10);
    lcd_write_cmd(0x11);
    delay_ms(120);
    lcd_write_cmd(0x3A); lcd_write_data(0x55);
    lcd_write_cmd(0x36); lcd_write_data(0x48);
    lcd_write_cmd(0x29);
    delay_ms(20);
}

void lcd_fill(uint16_t color)
{
    lcd_set_window(0, 0, LCD_WIDTH - 1U, LCD_HEIGHT - 1U);
    for (uint32_t i = 0; i < (uint32_t)LCD_WIDTH * LCD_HEIGHT; ++i) {
        lcd_write_data((uint8_t)(color >> 8));
        lcd_write_data((uint8_t)color);
    }
}

void lcd_draw_char(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg)
{
    if (c < 32 || c > 127) c = '?';
    const uint8_t *g = font5x7[(uint8_t)c - 32U];

    lcd_set_window(x, y, x + 5U, y + 7U);
    for (uint8_t row = 0; row < 8U; ++row) {
        for (uint8_t col = 0; col < 6U; ++col) {
            uint16_t px = (col < 5U && ((g[col] >> row) & 0x1U)) ? color : bg;
            lcd_write_data((uint8_t)(px >> 8));
            lcd_write_data((uint8_t)px);
        }
    }
}

void lcd_draw_string(uint16_t x, uint16_t y, const char *s, uint16_t color, uint16_t bg)
{
    while (*s != '\0') {
        lcd_draw_char(x, y, *s++, color, bg);
        x += 6U;
    }
}
