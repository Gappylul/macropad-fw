#include "usart.h"
#include "gpio.h"

void usart2_init(uint32_t pclk_hz, uint32_t baud) {
    RCC->APB1ENR1 |= RCC_APB1ENR1_USART2EN;
    (void)RCC->APB1ENR1;
    gpio_mode_af(GPIOA, 2, 7);
    gpio_mode_af(GPIOA, 3, 7);
    USART2->BRR = (pclk_hz + baud / 2U) / baud;
    USART2->CR1 = USART_CR1_UE | USART_CR1_TE;
}

void usart2_write_char(char c) {
    while (!(USART2->ISR & (1U << 7)));
    USART2->TDR = (uint8_t)c;
}