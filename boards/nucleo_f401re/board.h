#pragma once
#include "stm32f4xx.h"

#define BOARD_SYSCLK_HZ  16000000U
#define BOARD_PCLK1_HZ   16000000U

#define BOARD_LED_PORT   GPIOA
#define BOARD_LED_PIN    5
#define BOARD_BTN_PORT   GPIOC
#define BOARD_BTN_PIN    13

void board_init(void);