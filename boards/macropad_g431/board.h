#pragma once
#include "stm32g4xx.h"

#define BOARD_SYSCLK_HZ  16000000U

#define BOARD_LED_PORT   GPIOC
#define BOARD_LED_PIN    13

void board_init(void);