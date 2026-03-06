#include "stm32f429.h"
#include "gpio.h"

void gpio_set_output(uint32_t port, uint8_t pin)
{
    GPIO_MODER(port) &= ~(3U << (pin * 2U));
    GPIO_MODER(port) |=  (1U << (pin * 2U));
    GPIO_OTYPER(port) &= ~(1U << pin);
    GPIO_OSPEEDR(port) |= (3U << (pin * 2U));
}

void gpio_set_analog(uint32_t port, uint8_t pin)
{
    GPIO_MODER(port) |= (3U << (pin * 2U));
    GPIO_PUPDR(port) &= ~(3U << (pin * 2U));
}

void gpio_set_alt_func(uint32_t port, uint8_t pin, uint8_t af)
{
    GPIO_MODER(port) &= ~(3U << (pin * 2U));
    GPIO_MODER(port) |=  (2U << (pin * 2U));
    GPIO_OSPEEDR(port) |= (3U << (pin * 2U));

    if (pin < 8U) {
        GPIO_AFRL(port) &= ~(0xFU << (pin * 4U));
        GPIO_AFRL(port) |= ((uint32_t)af << (pin * 4U));
    } else {
        uint8_t p = pin - 8U;
        GPIO_AFRH(port) &= ~(0xFU << (p * 4U));
        GPIO_AFRH(port) |= ((uint32_t)af << (p * 4U));
    }
}

void gpio_write(uint32_t port, uint8_t pin, uint8_t state)
{
    if (state) {
        GPIO_BSRR(port) = (1U << pin);
    } else {
        GPIO_BSRR(port) = (1U << (pin + 16U));
    }
}
