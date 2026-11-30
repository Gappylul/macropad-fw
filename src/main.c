#include "board.h"
#include "gpio.h"
#include "systick.h"
#include "matrix.h"

static void on_key(uint8_t key, bool pressed) { (void)key; (void)pressed; }

int main(void) {
    board_init();
    gpio_mode_output(BOARD_LED_PORT, BOARD_LED_PIN);
    matrix_init(on_key);

    uint32_t last = get_ticks();
    while (1) {
        uint32_t now = get_ticks();
        if (now != last) {
            last = now;
            matrix_scan();
            if (matrix_state()) gpio_set(BOARD_LED_PORT, BOARD_LED_PIN);
            else                gpio_clear(BOARD_LED_PORT, BOARD_LED_PIN);
        }
        __WFI();
    }
}
