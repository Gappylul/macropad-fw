#include "systick.h"
#include "board.h"

static volatile uint32_t ms_ticks;

void SysTick_Handler(void) { ms_ticks++; }

void systick_init(uint32_t cpu_hz) {
    SysTick_Config(cpu_hz / 1000U);
    NVIC_SetPriority(SysTick_IRQn, 0);
}

uint32_t get_ticks(void) { return ms_ticks; }

void delay_ms(uint32_t ms) {
    uint32_t start = ms_ticks;
    while ((ms_ticks - start) < ms) __WFI();
}