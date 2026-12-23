#ifndef BOARD_STM32_H
#define BOARD_STM32_H
#include "stm32g4xx_hal.h"
void board_init(void);
void board_start_tick(void);      /* 1 ms protection tick and the watchdog */
void board_kick_watchdog(void);
void board_panic(void) __attribute__((noreturn));
#endif
