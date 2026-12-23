/* Hardware interface used by app.c and rm3100.c.
 * board/board_stm32.c implements it on the NUCLEO-G474RE.
 * tests/sim_board.c implements it on a PC so the same application code can be tested. */
#ifndef BOARD_H
#define BOARD_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum { AXIS_X, AXIS_Y, AXIS_Z, AXIS_COUNT };
enum { LED_IDLE, LED_RUN, LED_FAULT, LED_COUNT };
enum { SPARE_INPUT, SPARE_LOW, SPARE_HIGH };
enum { MAG_BUS_NONE, MAG_BUS_I2C, MAG_BUS_SPI };

/* Averages of the last ~1 ms, in 12-bit ADC counts. */
typedef struct {
    float isense[AXIS_COUNT];
    float ipropi[AXIS_COUNT];
    float ntc_driver[AXIS_COUNT];
    float ntc_coil[AXIS_COUNT];
    float vdda_mv;
    float mcu_temp_c;
} board_adc_t;

uint32_t    board_millis(void);
const char *board_reset_cause(void);
void        board_lock(void);      /* holds off app_tick_1ms() */
void        board_unlock(void);

void board_read_adc(board_adc_t *out);
bool board_stop_switch_closed(void);
bool board_nfault_high(int axis);

void board_driver_enable(int axis, bool on);
void board_driver_clear_pulse(int axis);               /* 30 us low pulse on DRV_EN */
void board_pwm_set(int axis, int duty_a, int duty_b);  /* 0..DUTY_FULL; A = IN2 (coil +), B = IN1 (coil -) */
void board_pwm_frequency(uint32_t hz);

void board_led(int led, bool on);
void board_fan(bool on);
void board_buzzer(bool on);
void board_spare(int mode);
bool board_spare_level(void);

bool board_mag_read(int bus, uint8_t addr, uint8_t reg, uint8_t *data, size_t len);
bool board_mag_write(int bus, uint8_t addr, uint8_t reg, const uint8_t *data, size_t len);
bool board_mag_drdy(void);

int  board_getc(void);                                 /* -1 when nothing has been received */
void board_write(const char *data, size_t len);

#endif
