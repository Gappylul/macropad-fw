#include "board.h"
#include "systick.h"

void board_init(void) {
    systick_init(BOARD_SYSCLK_HZ);
}