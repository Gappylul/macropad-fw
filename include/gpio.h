#pragma once
#include <stdint.h>
#include "board.h"

typedef enum { GPIO_PULL_NONE = 0, GPIO_PULL_UP = 1, GPIO_PULL_DOWN = 2 } gpio_pull_t;

void gpio_clock_enable(GPIO_TypeDef *port);
void gpio_mode_output(GPIO_TypeDef *port, uint8_t pin);
void gpio_mode_input(GPIO_TypeDef *port, uint8_t pin, gpio_pull_t pull);
void gpio_mode_af(GPIO_TypeDef *port, uint8_t pin, uint8_t af);

static inline void gpio_set(GPIO_TypeDef *p, uint8_t pin)   { p->BSRR = 1U << pin; }
static inline void gpio_clear(GPIO_TypeDef *p, uint8_t pin) { p->BSRR = 1U << (pin + 16U); }
static inline int  gpio_read(GPIO_TypeDef *p, uint8_t pin)  { return (int)((p->IDR >> pin) & 1U); }
static inline void gpio_toggle(GPIO_TypeDef *p, uint8_t pin) {
    uint32_t m = 1U << pin, odr = p->ODR;
    p->BSRR = ((odr & m) << 16) | (~odr & m);
}