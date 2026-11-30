#include "gpio.h"

void gpio_clock_enable(GPIO_TypeDef *port) {
    RCC->AHB2ENR |= 1U << (((uint32_t)port - GPIOA_BASE) / 0x400U);
    (void)RCC->AHB2ENR;
}

void gpio_mode_output(GPIO_TypeDef *port, uint8_t pin) {
    gpio_clock_enable(port);
    port->MODER = (port->MODER & ~(3U << (pin * 2U))) | (1U << (pin * 2U));
}

void gpio_mode_input(GPIO_TypeDef *port, uint8_t pin, gpio_pull_t pull) {
    gpio_clock_enable(port);
    port->MODER &= ~(3U << (pin * 2U));
    port->PUPDR = (port->PUPDR & ~(3U << (pin * 2U))) | ((uint32_t)pull << (pin * 2U));
}

void gpio_mode_af(GPIO_TypeDef *port, uint8_t pin, uint8_t af) {
    gpio_clock_enable(port);
    port->MODER = (port->MODER & ~(3U << (pin * 2U))) | (2U << (pin * 2U));
    uint32_t sh = (pin & 7U) * 4U;
    port->AFR[pin >> 3] = (port->AFR[pin >> 3] & ~(0xFU << sh)) | ((uint32_t)af << sh);
}