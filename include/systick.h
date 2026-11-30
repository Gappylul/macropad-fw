#pragma once
#include <stdint.h>

void     systick_init(uint32_t cpu_hz);
uint32_t get_ticks(void);
void     delay_ms(uint32_t ms);