#ifndef DRV_LCD_H
#define DRV_LCD_H

#include <stdint.h>

void lcd_init(void);
void lcd_fill(uint16_t color);
void lcd_draw_char(uint16_t x, uint16_t y, char c, uint16_t color, uint16_t bg);
void lcd_draw_string(uint16_t x, uint16_t y, const char *s, uint16_t color, uint16_t bg);

#endif
