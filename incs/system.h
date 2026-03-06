#ifndef SYSTEM_H
#define SYSTEM_H

#include <stdint.h>

void system_clock_config_180mhz(void);
void systick_init(uint32_t ticks_per_ms);
void delay_ms(uint32_t ms);

#endif
