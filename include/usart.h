#pragma once
#include <stdint.h>

void usart2_init(uint32_t pclk_hz, uint32_t baud);
void usart2_write_char(char c);