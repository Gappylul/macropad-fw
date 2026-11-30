#include "matrix.h"
#include "board.h"
#include "gpio.h"

#ifdef MATRIX_ROWS

#define DEBOUNCE_TICKS 5

typedef struct { GPIO_TypeDef *port; uint8_t pin; } pin_t;
static const pin_t rows[MATRIX_ROWS] = MATRIX_ROW_PINS;
static const pin_t cols[MATRIX_COLS] = MATRIX_COL_PINS;

static matrix_cb_t callback;
static uint16_t stable;
static uint8_t  counter[MATRIX_ROWS * MATRIX_COLS];

static void settle(void) { for (volatile int i = 0; i < 20; i++) __NOP(); }

void matrix_init(matrix_cb_t cb) {
    callback = cb;
    for (int r = 0; r < MATRIX_ROWS; r++) {
        gpio_clock_enable(rows[r].port);
        gpio_set(rows[r].port, rows[r].pin);
        gpio_mode_output(rows[r].port, rows[r].pin);
    }
    for (int c = 0; c < MATRIX_COLS; c++)
        gpio_mode_input(cols[c].port, cols[c].pin, GPIO_PULL_UP);
}

void matrix_scan(void) {
    uint16_t raw = 0;
    for (int r = 0; r < MATRIX_ROWS; r++) {
        gpio_clear(rows[r].port, rows[r].pin);
        settle();
        for (int c = 0; c < MATRIX_COLS; c++)
            if (!gpio_read(cols[c].port, cols[c].pin))
                raw |= 1U << (r * MATRIX_COLS + c);
        gpio_set(rows[r].port, rows[r].pin);
    }

    for (int k = 0; k < MATRIX_ROWS * MATRIX_COLS; k++) {
        bool now = (raw >> k) & 1U, was = (stable >> k) & 1U;
        if (now == was) { counter[k] = 0; continue; }
        if (++counter[k] >= DEBOUNCE_TICKS) {
            counter[k] = 0;
            stable ^= 1U << k;
            if (callback) callback((uint8_t)k, now);
        }
    }
}

uint16_t matrix_state(void) { return stable; }

#endif