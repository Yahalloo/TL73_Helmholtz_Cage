#include "app.h"
#include "board_stm32.h"

static volatile uint32_t ticks;

int main(void)
{
    HAL_Init();
    board_init();
    app_init();
    board_start_tick();

    uint32_t seen = ticks;
    for (;;) {
        app_poll();
        if (ticks != seen) {          /* the watchdog is fed only while the protection tick is alive */
            seen = ticks;
            board_kick_watchdog();
        }
    }
}

void TIM6_DAC_IRQHandler(void)
{
    TIM6->SR = 0;
    app_tick_1ms();
    ticks++;
}

void SysTick_Handler(void)    { HAL_IncTick(); }
void NMI_Handler(void)        { board_panic(); }
void HardFault_Handler(void)  { board_panic(); }
void MemManage_Handler(void)  { board_panic(); }
void BusFault_Handler(void)   { board_panic(); }
void UsageFault_Handler(void) { board_panic(); }
