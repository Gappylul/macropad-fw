#include <stdio.h>
#include "board.h"
#include "gpio.h"
#include "systick.h"

#define DEBOUNCE_MS 50

#ifdef BOARD_BTN_PORT
#include "exti.h"

static volatile uint32_t button_presses, last_press_ms;

static void on_button(void) {
    uint32_t now = get_ticks();
    if ((now - last_press_ms) >= DEBOUNCE_MS) {
        last_press_ms = now;
        button_presses++;
    }
}
#endif

int main(void) {
    board_init();
    gpio_mode_output(BOARD_LED_PORT, BOARD_LED_PIN);
#ifdef BOARD_BTN_PORT
    exti_attach(BOARD_BTN_PORT, BOARD_BTN_PIN, GPIO_PULL_NONE,
                EXTI_TRIGGER_FALLING, on_button);
    uint32_t handled = 0;
#endif

    uint32_t count = 0;
    uint32_t last_blink = get_ticks(), last_print = last_blink;

    while (1) {
        uint32_t now = get_ticks();

        if (now - last_blink >= 500) {
            last_blink = now;
            gpio_toggle(BOARD_LED_PORT, BOARD_LED_PIN);
        }
        if (now - last_print >= 1000) {
            last_print = now;
            printf("Tick Count: %lu ms | Counter: %lu\n",
                   (unsigned long)now, (unsigned long)count++);
        }
#ifdef BOARD_BTN_PORT
        uint32_t p = button_presses;
        if (p != handled) {
            handled = p;
            printf("Button pressed! Total: %lu\n", (unsigned long)p);
        }
#endif
        __WFI();
    }
}