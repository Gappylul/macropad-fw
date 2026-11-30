#include "exti.h"

#define EXTI_PRIORITY 5

static exti_callback_t callbacks[16];

static IRQn_Type pin_to_irq(uint8_t pin) {
    if (pin <= 4) return (IRQn_Type)(EXTI0_IRQn + pin);
    if (pin <= 9) return EXTI9_5_IRQn;
    return EXTI15_10_IRQn;
}

void exti_attach(GPIO_TypeDef *port, uint8_t pin, gpio_pull_t pull,
                 exti_trigger_t trigger, exti_callback_t cb) {
    if (pin > 15) return;
    gpio_mode_input(port, pin, pull);
    RCC->APB2ENR |= RCC_APB2ENR_SYSCFGEN;
    (void)RCC->APB2ENR;

    uint32_t port_idx = ((uint32_t)port - GPIOA_BASE) / 0x400U;
    uint32_t sh = (pin & 3U) * 4U;
    SYSCFG->EXTICR[pin >> 2] = (SYSCFG->EXTICR[pin >> 2] & ~(0xFU << sh)) | (port_idx << sh);

    callbacks[pin] = cb;
    uint32_t m = 1U << pin;
    if (trigger & EXTI_TRIGGER_RISING)  EXTI->RTSR1 |= m; else EXTI->RTSR1 &= ~m;
    if (trigger & EXTI_TRIGGER_FALLING) EXTI->FTSR1 |= m; else EXTI->FTSR1 &= ~m;
    EXTI->PR1 = m;
    EXTI->IMR1 |= m;
    EXTI->IMR1 |= m;

    IRQn_Type irq = pin_to_irq(pin);
    NVIC_SetPriority(irq, EXTI_PRIORITY);
    NVIC_EnableIRQ(irq);
}

void exti_detach(uint8_t pin) {
    if (pin > 15) return;
    EXTI->IMR1 &= ~(1U << pin);
    callbacks[pin] = 0;
}

static void dispatch(uint8_t first, uint8_t last) {
    uint32_t pending = EXTI->PR1 & EXTI->IMR1;
    for (uint8_t l = first; l <= last; l++) {
        uint32_t m = 1U << l;
        if (pending & m) {
            EXTI->PR1 = m;
            if (callbacks[l]) callbacks[l]();
        }
    }
}

void EXTI0_IRQHandler(void)     { dispatch(0, 0); }
void EXTI1_IRQHandler(void)     { dispatch(1, 1); }
void EXTI2_IRQHandler(void)     { dispatch(2, 2); }
void EXTI3_IRQHandler(void)     { dispatch(3, 3); }
void EXTI4_IRQHandler(void)     { dispatch(4, 4); }
void EXTI9_5_IRQHandler(void)   { dispatch(5, 9); }
void EXTI15_10_IRQHandler(void) { dispatch(10, 15); }