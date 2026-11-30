#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef void (*matrix_cb_t)(uint8_t key, bool pressed);

void     matrix_init(matrix_cb_t cb);
void     matrix_scan(void);
uint16_t matrix_state(void);