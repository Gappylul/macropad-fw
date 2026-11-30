#pragma once
#include "stm32g4xx.h"

#define BOARD_SYSCLK_HZ  16000000U

#define BOARD_LED_PORT   GPIOC
#define BOARD_LED_PIN    13

#define MATRIX_ROWS 3
#define MATRIX_COLS 4
#define MATRIX_ROW_PINS { {GPIOA, 0}, {GPIOA, 1}, {GPIOA, 2} }
#define MATRIX_COL_PINS { {GPIOB, 0}, {GPIOB, 1}, {GPIOB, 2}, {GPIOB, 3} }

void board_init(void);