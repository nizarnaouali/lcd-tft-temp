#ifndef DRV_GPIO_H
#define DRV_GPIO_H

#include <stdint.h>

void gpio_set_output(uint32_t port, uint8_t pin);
void gpio_set_analog(uint32_t port, uint8_t pin);
void gpio_set_alt_func(uint32_t port, uint8_t pin, uint8_t af);
void gpio_write(uint32_t port, uint8_t pin, uint8_t state);

#endif
