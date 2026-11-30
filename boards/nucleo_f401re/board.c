#include "board.h"
#include "systick.h"
#include "usart.h"
#include "console.h"

void board_init(void) {
    systick_init(BOARD_SYSCLK_HZ);
    usart2_init(BOARD_PCLK1_HZ, 115200);
}

int console_write(const char *buf, int len) {
    for (int i = 0; i < len; i++) {
        if (buf[i] == '\n') usart2_write_char('\r');
        usart2_write_char(buf[i]);
    }
    return len;
}