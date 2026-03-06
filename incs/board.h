#ifndef BOARD_H
#define BOARD_H

#include <stdint.h>
#include "stm32f429.h"

#define LCD_WIDTH   240U
#define LCD_HEIGHT  320U

#define LCD_CS_PORT   GPIOC_BASE
#define LCD_CS_PIN    2U
#define LCD_DC_PORT   GPIOD_BASE
#define LCD_DC_PIN    13U
#define LCD_RST_PORT  GPIOD_BASE
#define LCD_RST_PIN   12U

#endif
