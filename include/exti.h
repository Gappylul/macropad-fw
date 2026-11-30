#pragma once
#include "gpio.h"

typedef enum {
    EXTI_TRIGGER_RISING  = 1,
    EXTI_TRIGGER_FALLING = 2,
    EXTI_TRIGGER_BOTH    = 3
} exti_trigger_t;

typedef void (*exti_callback_t)(void);

void exti_attach(GPIO_TypeDef *port, uint8_t pin, gpio_pull_t pull,
                 exti_trigger_t trigger, exti_callback_t cb);
void exti_detach(uint8_t pin);